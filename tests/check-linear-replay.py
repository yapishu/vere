#!/usr/bin/env python3
"""Compare replay telemetry against a log with fresh full walks at every event."""

import argparse
from collections import Counter
from pathlib import Path
import re
from statistics import median

ROW = re.compile(rb"linear event=(\d+) ns=(\d+) mode=(\w+) pairs=(\d+) "
                 rb"skipped=\d+ full=(\d+) hits=\d+ saved=(\d+) reuse=(\d+) "
                 rb"value=([a-f0-9]{32})")


def read(path, fresh=False):
    data = path.read_bytes()
    if b"playback complete" not in data or b"mismatch" in data:
        raise ValueError(f"{path} failed replay")
    rows = {}
    for event, ns, mode, pairs, full, saved, reuse, value in ROW.findall(data):
        n = int(event)
        if n in rows or (fresh and (mode == b"delta" or int(pairs)
                                    or int(saved) or int(reuse))):
            raise ValueError(f"{path} duplicate or non-fresh reference at {n}")
        rows[n] = (value, int(ns), mode.decode(), int(pairs), int(full))
    if not rows or list(rows) != list(range(min(rows), max(rows) + 1)):
        raise ValueError(f"{path} missing or unordered events")
    if fresh and (rows[min(rows)][2] != "initial" or b"linear resume=" in data):
        raise ValueError(f"{path} needs a cold reference")
    return rows


def compare(ref, path):
    rows = read(path)
    resume = re.search(rb"linear resume=(\d+)", path.read_bytes())
    start = int(resume[1]) + 1 if resume else min(ref)
    if list(rows) != list(range(start, max(ref) + 1)):
        raise ValueError(f"{path} expected events {start} through {max(ref)}")
    for event, row in rows.items():
        if row[0] != ref[event][0]:
            raise ValueError(f"{path} mismatch at {event}")
    deltas = [r for r in rows.values() if r[2] == "delta"]
    print(path.name, len(rows), "matches", dict(Counter(r[2] for r in rows.values())),
          "walk seconds", round(sum(r[1] for r in rows.values()) / 1e9, 6),
          "full visits", sum(r[4] for r in rows.values()))
    if deltas:
        print("  median delta us", median(r[1] for r in deltas) / 1e3,
              "median unequal pairs", median(r[3] for r in deltas))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fresh", type=Path)
    parser.add_argument("logs", nargs="+", type=Path)
    args = parser.parse_args()
    reference = read(args.fresh, fresh=True)
    for log in args.logs:
        compare(reference, log)
