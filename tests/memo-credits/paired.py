"""Run both policies at each of four matched addresses on swapped physical cores."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import subprocess
import sys

from placement import verify

cli = argparse.ArgumentParser(description=__doc__)
cli.add_argument("matrix", type=Path, help="output of placement.sh")
cli.add_argument("work", type=Path, help="fixture tree with rss.patch")
cli.add_argument("fresh", type=Path, help="fresh fake ship with the arm")
cli.add_argument("regular", type=Path, help="main series with the arm")
cli.add_argument("admin", type=Path, help="role series with the arm")
cli.add_argument("other", type=Path, help="main series with unmodified Hoon")
cli.add_argument("out", type=Path)
cli.add_argument("--cores", type=int, nargs=8, default=list(range(0, 16, 2)))
args = cli.parse_args()
assert len(set(args.cores)) == 8
verify(args.matrix)
args.out.mkdir()


def measure(i):
    pad = (i + 1) * 16
    folder = args.out / f"{group}-{pad}"
    cmd = [
        sys.executable,
        "-B",
        Path(__file__).with_name("measure.py"),
        args.matrix / f"base-{pad}",
        args.matrix / f"test-{pad}",
        args.work,
        args.fresh,
        args.other if group == "desks" else args.regular,
        args.admin,
        folder,
        "--cores",
        *map(str, args.cores[2 * i : 2 * i + 2]),
        "--rounds",
        "2",
        "--limits",
        str(limit),
        str(limit),
        "--cases",
        *cases,
    ]
    with folder.with_suffix(".log").open("x") as log:
        subprocess.run(cmd, stdout=log, check=True)
    rows = []
    for line in (folder / "times.jsonl").read_text().splitlines():
        r = json.loads(line)
        r["offset"] = pad
        r["trial"] += 2 * i
        rows.append(r)
    assert len(rows) == 4 * len(cases)
    return rows


with ThreadPoolExecutor(4) as pool:
    for group, limit, cases in [
        ("default", 50000, ["admin", "docket"]),
        ("desks", 50000, ["harness", "hits", "jars"]),
        ("wide", 200000, ["admin", "shared", "install"]),
    ]:
        with (args.out / f"aligned-{group}.jsonl").open("x") as out:
            for batch in pool.map(measure, range(4)):
                for row in batch:
                    print(json.dumps(row), file=out)
        print(group, flush=True)
