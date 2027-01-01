"""Assemble pinned desks from local git objects, without building in the checkouts."""
import argparse
from hashlib import sha256
import io
import json
from pathlib import Path
import shutil
import subprocess
import tarfile
import tempfile

import yaml

ARVO = "e1503d28f5d9d0d5622d74eeb96d19e5c1b2ea56"
TLON = "4cbb7afe2a134071fd8485a0c2d01967e4113a03"
MARKS = {"jars": ["txt"], "hits": ["hoon", "kelvin", "noun", "txt"]}

# Desk, repository directory, commit, optional subdirectory.
DESKS = {
    "jars": ("jars", "12474ed29aa1dd8a3b10ee2c1cf97d66dbb43c51", ""),
    "hits": ("hits", "2cba940dfa15f8258177c2bb375c11bb11b974c8", ""),
    "mcp": ("mcp", "8698066fb6d390b519f8b363f16080774c2a7228", ""),
    "harness": ("tlon-apps", TLON, "packages/harness"),
    "groups": ("tlon-apps", TLON, ""),
}


def git(repo, *args):
    return subprocess.check_output(["git", "-C", repo, *args])


def assemble(repos, out, name, repo, rev, subdir):
    paths = [subdir or "desk"]
    if name in ("mcp", "groups"):
        paths.append("desk-deps.yaml")
    data = git(repos / repo, "archive", rev, *paths)
    dest = out / name
    dest.mkdir()
    with tempfile.TemporaryDirectory() as tmp:
        with tarfile.open(fileobj=io.BytesIO(data)) as archive:
            archive.extractall(tmp, filter="data")
        root = Path(tmp) / subdir
        manifest = root / "desk-deps.yaml"
        if manifest.exists():
            for dep in yaml.safe_load(manifest.read_text()).values():
                if dep["url"] == "file:///desk":
                    source, commit, export = repo, rev, "desk"
                else:
                    source = Path(dep["url"]).stem
                    commit, export = dep["rev"], dep["export"]
                for filename in dep["files"]:
                    target = dest / filename
                    target.parent.mkdir(parents=True, exist_ok=True)
                    target.write_bytes(git(repos / source, "show", f"{commit}:{export}/{filename}"))
        shutil.copytree(root / "desk", dest, dirs_exist_ok=True,
                        ignore=shutil.ignore_patterns("tests-integration", ".gitkeep"))
    if name == "groups":
        (dest / "commit.txt").write_text(rev[:12] + "\n")
    if name == "hits":
        (dest / "LICENSE").unlink()  # No Clay mark for an extensionless file.
    for mark in MARKS.get(name, []):
        target = dest / "mar" / (mark + ".hoon")
        if target.exists():
            raise FileExistsError(target)
        target.write_bytes(git(repos / "urbit", "show", f"{ARVO}:pkg/base-dev/mar/{mark}.hoon"))
    files = sorted((p for p in dest.rglob("*") if p.is_file()), key=str)
    digest = sha256()
    for path in files:
        digest.update(f"{sha256(path.read_bytes()).hexdigest()}  ./{path.relative_to(dest)}\n".encode())
    return dict(commit=rev, files=len(files), sha256=digest.hexdigest())


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("repos", type=Path)
    cli.add_argument("out", type=Path)
    args = cli.parse_args()
    args.out.mkdir()
    print(json.dumps({name: assemble(args.repos, args.out, name, *spec)
                      for name, spec in DESKS.items()}, indent=2))
