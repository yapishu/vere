"""Summarize balanced pairs and verify the release measurements."""

import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
from statistics import mean, median


def summarize(path):
    groups = defaultdict(dict)
    replay = None
    for line in path.read_text().splitlines():
        r = json.loads(line)
        if replay is None:
            replay = "events" in r
        assert ("events" in r) == replay
        name = r.get("case", "replay")
        key = (r["trial"], r["build"])
        assert key not in groups[name] and r["build"] in ("base", "test")
        assert r["wall_s"] > 0
        if replay:
            assert r["events"] > 0 and r["cpu_s"] > 0
        else:
            assert r["agents"] == {"harness": 3, "hits": 2, "jars": 1}.get(name, 25)
            if r["name"] == "groups":
                assert r["init"] == "[0 %avow 0 %noun 0 0]"
            assert r["sand"] == 4
        groups[name][key] = r
    assert groups
    out = {}
    for name, raw in groups.items():
        n = len(raw) // 2
        assert n > 0 and n % 2 == 0 and len(raw) == 2 * n
        a, b = [[raw[i, label] for i in range(1, n + 1)] for label in ("base", "test")]
        cpus = Counter(r["cpu"] for r in a)
        if "offset" in a[0]:
            assert len(cpus) == n == 8
            for idx in range(4):
                i = 2 * idx
                assert {r["offset"] for r in a[i : i + 2] + b[i : i + 2]} == {
                    16 * (idx + 1)
                }
                assert a[i]["cpu"] == b[i + 1]["cpu"] and a[i + 1]["cpu"] == b[i]["cpu"]
                assert len({r["limit"] for r in a + b}) == 1
        else:
            assert len(cpus) == 2 and set(cpus.values()) == {n // 2}
        assert cpus == Counter(r["cpu"] for r in b)
        diff = []
        for x, y in zip(a, b, strict=True):
            assert x["cpu"] != y["cpu"]
            if replay:
                assert x["events"] == y["events"]
            else:
                assert (x["mode"], x["name"]) == (y["mode"], y["name"])
            diff.append(100 * (1 - y["wall_s"] / x["wall_s"]))
        wall = [mean(r["wall_s"] for r in rows) for rows in (a, b)]
        cpu_key = "cpu_s" if replay else "worker_cpu_s"
        cpu = [mean(r[cpu_key] for r in rows) for rows in (a, b)]
        result = dict(
            pairs=n,
            wins=sum(z > 0 for z in diff),
            wall_s=[round(t, 4) for t in wall],
            cpu_s=[round(t, 4) for t in cpu],
            time_saved_pct=round(100 * (1 - wall[1] / wall[0]), 3),
            median_paired_pct=round(median(diff), 3),
        )
        if not replay:
            result["mean_peak_mib"] = [
                round(mean(r["worker_peak_kib"] for r in rows) / 1024, 3)
                for rows in (a, b)
            ]
            result["largest_paired_delta_mib"] = round(
                max(
                    y["worker_peak_kib"] - x["worker_peak_kib"]
                    for x, y in zip(a, b, strict=True)
                )
                / 1024,
                3,
            )
        out[name] = result
    return out


def capacity(path):
    groups = defaultdict(list)
    positions = Counter()
    trials = Counter()
    for r in json.loads(path.read_text()):
        group = r["build"], r["limit"]
        assert r["agents"] == 25 and r["init"] == "[0 %avow 0 %noun 0 0]"
        assert r["mode"] == "update" and r["sand"] == 4
        groups[group].append(r)
        positions[group, r["position"]] += 1
        trials[group, r["trial"]] += 1
    assert set(groups) == {
        ("base", 50000),
        ("base", 100000),
        ("base", 200000),
        ("test", 50000),
    }
    for key in sorted(groups):
        assert all(positions[key, i] == trials[key, i] == 1 for i in range(1, 5))
        rows = groups[key]
        yield (
            ".".join(map(str, key)),
            dict(
                mean_wall_s=round(mean(r["wall_s"] for r in rows), 3),
                median_wall_s=round(median(r["wall_s"] for r in rows), 3),
                median_peak_mib=round(
                    median(r["worker_peak_kib"] for r in rows) / 1024, 3
                ),
                max_peak_mib=round(max(r["worker_peak_kib"] for r in rows) / 1024, 3),
            ),
        )


def placement(path):
    data = [json.loads(line) for line in path.read_text().splitlines()]
    cores = set(row["cpu"] for row in data)
    assert len(cores) == 8 and len(data) == 64
    for trial in range(1, 9):
        rows = [r for r in data if r["trial"] == trial]
        assert {r["cpu"] for r in rows} == cores
        assert {(r["build"], r["offset"]) for r in rows} == {
            (variant, fill)
            for variant in ("base", "test")
            for fill in range(16, 65, 16)
        }
    assert len({r["events"] for r in data}) == 1
    for n in [16, 32, 48, 64, None]:
        groups = [
            [
                r
                for r in data
                if (n is None or r["offset"] == n) and r["build"] == variant
            ]
            for variant in ("base", "test")
        ]
        assert all({r["cpu"] for r in g} == cores for g in groups)
        blocks = []
        for start in (1, 3, 5, 7):
            pair = [[r for r in g if r["trial"] in (start, start + 1)] for g in groups]
            assert Counter(r["cpu"] for r in pair[0]) == Counter(
                r["cpu"] for r in pair[1]
            )
            x, y = (mean(r["wall_s"] for r in g) for g in pair)
            blocks.append(round(100 * (1 - y / x), 3))
        wall = [mean(r["wall_s"] for r in g) for g in groups]
        cpu = [mean(r["cpu_s"] for r in g) for g in groups]
        yield (
            n or "all",
            dict(
                wall_s=[round(w, 4) for w in wall],
                cpu_s=[round(c, 4) for c in cpu],
                two_round_savings_pct=blocks,
                time_saved_pct=round(100 * (1 - wall[1] / wall[0]), 3),
            ),
        )


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("paths", nargs="*", type=Path, help="default to release data")
    args = cli.parse_args()
    data = Path(__file__).with_name("data")
    paths = args.paths or sorted([*data.glob("*.jsonl"), *data.glob("capacity*.json")])
    assert paths
    for path in paths:
        if path.name == "placement.jsonl":
            report = placement(path)
        elif path.name in ("capacity.json", "capacity-rss.json"):
            report = capacity(path)
        elif path.suffix != ".jsonl":
            cli.error(f"expected paired timings or a capacity sweep, got {path}")
        else:
            report = summarize(path).items()
        for name, row in report:
            print(path.stem, name, json.dumps(row))
