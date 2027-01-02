"""Paired wall-time savings and descriptive percentile bootstrap intervals."""
import argparse
import csv
import json
from pathlib import Path
from random import Random
from statistics import mean, median


def paired(table):
    pairs = [table[i] for i in range(len(table))]
    values = [(float(pair[4]["wall_s"]), float(pair[2048]["wall_s"])) for pair in pairs]
    a, b = zip(*values)
    rng = Random(475)
    samples = []
    for _ in range(20000):
        x, y = zip(*rng.choices(values, k=len(values)))
        samples.append(100 * (1 - sum(y) / sum(x)))
    samples.sort()
    out = dict(pairs=len(values), faster=sum(x > y for x, y in values),
               saved_pct=round(100 * (1 - sum(b)/sum(a)), 3),
               paired_median_pct=round(100 * median(1-y/x for x, y in values), 3),
               interval_pct=[round(samples[i], 3) for i in (500, 19499)])
    for sand in (4, 2048):
        entries = [p[sand] for p in pairs]
        fields = ("wall_s", "user_s", "sys_s", "minflt", "majflt", "peak_kib")
        out[sand] = {f: round(mean(float(x[f]) for x in entries), 6) for f in fields}
    return out


def summary(file):
    groups = {}
    with file.open() as stream:
        if file.suffix == ".jsonl":
            data = [json.loads(line) for line in stream]
            for row in data:
                row["series"] = ("prefault" if row.get("prefault") else file.parent.name)
                if "worker_peak_kib" in row:
                    row["peak_kib"] = row["worker_peak_kib"]
        else:
            data = list(csv.DictReader(stream))
    for row in data:
        key = row["series"] + "/" + row["name"]
        pair = groups.setdefault(key, {}).setdefault(int(row["pair"]), {})
        sand = int(row["sand"])
        if sand in pair or sand not in (4, 2048):
            raise ValueError("duplicate or unexpected sand setting")
        pair[sand] = row
    return {key: paired(group) for key, group in groups.items()}


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("runs", type=Path, nargs="+")
    args = p.parse_args()
    for file in args.runs:
        print(json.dumps(summary(file), indent=2))
