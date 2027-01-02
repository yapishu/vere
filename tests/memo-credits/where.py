"""Partition the work by whether a long +bran temporary memo miss encloses it."""

import argparse
import json
from pathlib import Path

import numpy as np

from ranges import BRAN, ROW, outer
from report import parse


def split(path):
    measurements = parse(path)
    counts = [
        int(line.split()[1])
        for line in (path / "log").read_text().splitlines()
        if line.startswith("RANGES ")
    ]
    data = {}
    with (path / "memos.bin").open("rb") as stream:
        for ((rev, agent), row), n in zip(measurements.items(), counts, strict=True):
            group = data.setdefault(rev, dict(ops=0, inside=0, calls=0, large=0))
            group["ops"] += row["ops"]
            m = np.fromfile(stream, dtype=ROW, count=n)
            assert len(m) == n and np.all(m["end"] <= row["ops"])
            i = outer(m, np.isin(m["label"] >> 32, BRAN))
            lengths = m["end"][i] - m["start"][i]
            assert int(lengths.sum()) <= row["ops"]
            group["inside"] += int(lengths.sum())
            group["calls"] += len(i)
            group["large"] += int((lengths >= 2**24).sum())
        assert not stream.read(1)
    for g in data.values():
        g["outside"] = g["ops"] - g["inside"]
    return data


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("base", type=Path)
    p.add_argument("test", type=Path)
    args = p.parse_args()
    a, b = split(args.base), split(args.test)
    assert a.keys() == b.keys()
    totals = {}
    for rev in a:
        x, y = a[rev], b[rev]
        delta = {k: x[k] - y[k] for k in ("ops", "inside", "outside")}
        totals[rev] = dict(base=x, test=y, saved=delta)
    print(json.dumps(totals, indent=2))
