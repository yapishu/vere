"""Count temporary result offers, evictions and reinsertions with usage.patch."""

import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

FIELDS = "offers skipped tables large awards evicted reinserted longest_chain".split()


def records(log):
    values = re.findall(rb"CREDITS ([0-9 ]+)", log)
    assert values
    return [dict(zip(FIELDS, map(int, x.split()), strict=True)) for x in values]


def totals(rows):
    out = {
        k: (max if k == "longest_chain" else sum)(r[k] for r in rows) for k in FIELDS
    }
    assert out["tables"] <= out["awards"] <= out["large"] <= out["offers"]
    assert out["longest_chain"] <= out["reinserted"] <= out["evicted"]
    assert out["reinserted"] <= 16 * out["awards"]
    return out


def replay(args):
    with tempfile.TemporaryDirectory() as temp:
        trial = Path(temp) / "trial"
        shutil.copytree(args.seed, trial)
        log = subprocess.check_output(
            [
                "taskset",
                "-c",
                str(args.cpu),
                args.binary,
                "play",
                "-y",
                "--loom",
                "32",
                "-n",
                str(args.last),
                trial,
            ],
            stderr=subprocess.STDOUT,
        )
    assert f"play: events {args.first}-{args.last} ".encode() in log
    assert f"play ({args.last}): done ".encode() in log
    batches = records(log)
    n = args.last - args.first + 1
    assert len(batches) == (n + 1023) // 1024
    return dict(events=n, totals=totals(batches), batches=batches)


def live(args):
    out = {}
    for folder in args.runs:
        rows = records((folder / "ship.log").read_bytes())
        assert folder.name not in out
        out[folder.name] = dict(
            tasks=len(rows),
            totals=totals(rows),
            busiest=max(rows, key=lambda row: row["offers"]),
        )
    return out


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    modes = p.add_subparsers(required=True)
    play = modes.add_parser("play")
    play.add_argument("binary", type=Path)
    play.add_argument("seed", type=Path)
    play.add_argument("cpu", type=int)
    play.add_argument("--first", type=int, default=95002)
    play.add_argument("--last", type=int, default=111385)
    play.set_defaults(run=replay)
    groups = modes.add_parser("groups")
    groups.add_argument("runs", type=Path, nargs="+", help="directories from groups.py")
    groups.set_defaults(run=live)
    a = p.parse_args()
    print(json.dumps(a.run(a), indent=2))
