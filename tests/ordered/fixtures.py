"""Extract the benchmark helpers and assemble desks from pinned Git objects."""
import argparse
import json
from pathlib import Path
import subprocess
import sys
import tarfile

HELPERS = "475d1a6f6c59b7bcec6a531e17cdb4be3b4795e8"
HERE = Path(__file__).resolve().parent


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("repos", type=Path)
    p.add_argument("out", type=Path)
    p.add_argument("--harness", action="store_true")
    args = p.parse_args()
    out = args.out.resolve()
    out.mkdir(exist_ok=True)
    (out / "bundle").mkdir()
    files = ["tests/greedy/desks.py", "tests/squash/boot.py",
             "tests/squash/prepare.py", "tests/squash/groups.py"]
    with subprocess.Popen(["git", "archive", HELPERS, *files], stdout=subprocess.PIPE) as proc:
        with tarfile.open(fileobj=proc.stdout, mode="r|") as archive:
            archive.extractall(out, filter="data")
        if proc.wait():
            raise RuntimeError("missing fixture revision")
    subprocess.run(["patch", "--fuzz=0", "-s", out / "tests/squash/groups.py",
                    HERE / "install.patch"], check=True)
    sys.path.insert(0, str(out / "tests/greedy"))
    from desks import assemble, DESKS
    names = ["hits", "jars"]
    if args.harness:
        names.extend(["groups", "harness"])
    manifest = {n: assemble(args.repos.resolve(), out / "bundle", n, *DESKS[n]) for n in names}
    (out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    expected = json.loads((HERE / "results.json").read_text())["revisions"]
    for name, data in manifest.items():
        if data != expected[name]:
            raise ValueError(f"{name} differs from the benchmark fixture")
        print(name, data["files"], data["sha256"])


if __name__ == "__main__":
    main()
