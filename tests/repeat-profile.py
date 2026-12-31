#!/usr/bin/env python3
"""Rank exact repeat opportunities in opt-in Vere profile logs."""
import argparse
import collections
import json
from pathlib import Path
import re

FIELDS = "formula axis battery bytes calls hits own repeated outer outside roots jets hints".split()


def read(paths):
    totals = collections.Counter()
    arms = collections.defaultdict(collections.Counter)
    for path in paths:
        with path.open(errors="replace") as f:
            for line in f:
                m = re.search(r"repeats (play|peek|eval) (event=.*)", line)
                if m:
                    fields = dict(x.split("=") for x in m[2].split())
                    del fields["event"]
                    totals.update({k: int(v) for k, v in fields.items()})
                    totals["scopes"] += 1
                if line.startswith("repeat-arm "):
                    row = dict(zip(FIELDS, map(int, line.split()[1:]), strict=True))
                    key = (row["formula"], row["axis"])
                    arms[key].update({k: row[k] for k in FIELDS[4:]})
    if not totals["scopes"]:
        raise ValueError("no complete profile headers")
    for field in ("hits", "outer", "outside", "repeated"):
        count = sum(r[field] for r in arms.values())
        if field == "hits":
            if count != totals[field]:
                raise ValueError("incomplete arm records")
        else:
            totals[field] = count
    if totals["outside"] > totals["outer"] or totals["outer"] > totals["ops"]:
        raise ValueError("inconsistent instruction totals")
    return totals, arms


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("logs", type=Path, nargs="+")
    parser.add_argument("--limit", type=int, default=12)
    parser.add_argument("--sort", choices=("outside", "outer", "repeated", "hits"),
                        default="outside")
    args = parser.parse_args()
    totals, arms = read(args.logs)
    order = sorted(arms, key=lambda k: arms[k][args.sort], reverse=True)
    rows = [dict(formula=a, axis=b, **arms[a, b]) for a, b in order[:args.limit]]
    print(json.dumps(dict(totals=totals, leaders=rows), indent=2))


if __name__ == "__main__":
    main()
