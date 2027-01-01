"""Run identical Hoon 135 compiler inputs and compare complete jammed products."""

from pathlib import Path
import argparse
import hashlib
import json
import resource
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "squash"))
from prepare import literal  # noqa: E402

FILES = [
    "lib/csv",
    "lib/number-to-words",
    "sys/vane/lick",
    "sys/vane/khan",
    "sys/vane/behn",
    "sys/vane/iris",
    "sys/vane/dill",
    "sys/vane/jael",
    "sys/hoon",
]


def run(binary, expr):
    with tempfile.TemporaryFile() as dst:
        start = time.monotonic()
        usage = resource.getrusage(resource.RUSAGE_CHILDREN)
        result = subprocess.run(
            [binary, "eval", "-j", "--loom", "32"],
            input=expr.encode(),
            stdout=dst,
            stderr=subprocess.PIPE,
            timeout=300,
            check=True,
        )
        end = resource.getrusage(resource.RUSAGE_CHILDREN)
        elapsed = time.monotonic() - start
        dst.seek(0)
        data = dst.read()
    if not data.startswith(b"\\x") or b"eval: bail" in result.stderr:
        raise ValueError(result.stderr[-600:])
    return data, dict(
        wall_s=round(elapsed, 4),
        cpu_s=round(end.ru_utime + end.ru_stime - usage.ru_utime - usage.ru_stime, 4),
    )


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("arvo", type=Path)
    cli.add_argument("binaries", nargs="+", type=Path)
    cli.add_argument("--reps", default=1, type=int)
    cli.add_argument("--skip-kernel", action="store_true")
    args = cli.parse_args()
    results = {}
    for name in FILES:
        if name == "sys/hoon" and args.skip_kernel:
            continue
        src = (args.arvo / (name + ".hoon")).read_bytes()
        typ = "%noun" if name == "sys/hoon" else "p:!>(.)"
        expr = f"=/  typ  {typ}\n(~(mint ut typ) %noun (ream {literal(src)}))\n"
        expected = None
        stats = [[] for _ in args.binaries]
        for rep in range(args.reps):
            for offset in range(len(stats)):
                i = (rep + offset) % len(stats)
                data, row = run(args.binaries[i], expr)
                if expected is None:
                    expected = data
                if data != expected:
                    raise ValueError((name, rep, i, "compiler output differs"))
                stats[i].append(row)
        results[name] = dict(
            escaped_jam_sha256=hashlib.sha256(expected).hexdigest(), runs=stats
        )
        print(
            name,
            [round(sum(x["cpu_s"] for x in rs) / len(rs), 4) for rs in stats],
            file=sys.stderr,
            flush=True,
        )
    print(json.dumps(results, indent=2))


if __name__ == "__main__":
    main()
