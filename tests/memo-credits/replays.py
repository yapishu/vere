"""Compare two binaries on paired replays of a private stopped checkpoint."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import subprocess
import sys

p = argparse.ArgumentParser(description=__doc__)
p.add_argument("driver", type=Path)
p.add_argument("seed", type=Path)
p.add_argument("base", type=Path)
p.add_argument("test", type=Path)
p.add_argument("out", type=Path)
p.add_argument("--first", type=int, default=95002)
p.add_argument("--last", type=int, default=111385)
p.add_argument("--cores", type=int, nargs=2, required=True)
p.add_argument("--rounds", type=int, default=8)
args = p.parse_args()
assert args.cores[0] != args.cores[1] and args.rounds > 0


def run(label, exe, cpu, r):
    row = json.loads(
        subprocess.check_output(
            [
                sys.executable,
                "-B",
                args.driver,
                exe,
                args.seed,
                str(cpu),
                str(args.first),
                str(args.last),
            ]
        )
    )
    assert row["events"] == args.last - args.first + 1 and row["cpu"] == cpu
    return dict(build=label, trial=r, **row)


with ThreadPoolExecutor(2) as pool, args.out.open("x") as log:
    for r in range(1, args.rounds + 1):
        pair = [
            pool.submit(run, lab, exe, args.cores[(r + i - 1) % 2], r)
            for i, (lab, exe) in enumerate([("base", args.base), ("test", args.test)])
        ]
        rows = [f.result() for f in pair]
        for row in rows:
            print(json.dumps(row), file=log, flush=True)
        print(r, *((round(row["wall_s"], 3), row["cpu_s"]) for row in rows), flush=True)
