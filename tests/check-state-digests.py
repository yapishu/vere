#!/usr/bin/env python3
"""Check incremental state names against one or more disjoint fresh replay logs."""

import argparse
from pathlib import Path
import re
from statistics import median

ROW = re.compile(rb"digest event=(\d+) ns=(\d+) new=(\d+) cached=(\d+) sha256=([0-9a-f]{64})")


def collect(paths, fresh):
    data = {}
    for path in paths:
        log = path.read_bytes()
        if b"playback complete" not in log or b"mug mismatch" in log:
            raise ValueError(f"incomplete replay or mug mismatch in {path}")
        for event, ns, new, cached, digest in ROW.findall(log):
            n = int(event)
            if n in data or (fresh and new != cached):
                raise ValueError(f"duplicate event or nonempty reference cache at {n}")
            data[n] = (int(ns), int(new), digest)
    return data


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("incremental", type=Path)
    parser.add_argument("fresh", type=Path, nargs="+")
    args = parser.parse_args()
    inc = collect([args.incremental], False)
    full = collect(args.fresh, True)
    if not inc or sorted(inc) != list(range(min(inc), max(inc) + 1)) or inc.keys() != full.keys():
        raise ValueError("expected the same contiguous event range")
    for n in sorted(inc):
        if inc[n][2] != full[n][2]:
            raise ValueError(f"digest mismatch at {n}")
    print(f"{len(inc)} identical roots, events {min(inc)} through {max(inc)}")
    for name, data in [("incremental", inc), ("fresh", full)]:
        elapsed = [row[0] for row in data.values()]
        print(name, "seconds", sum(elapsed) / 1e9, "median us", median(elapsed) / 1e3,
              "stored values", sum(row[1] for row in data.values()))


if __name__ == "__main__":
    main()
