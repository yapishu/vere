"""Compare completed mint calls across two Groups revisions. Uses NumPy."""

from pathlib import Path
import json
import re
import sys
import numpy as np

KEY = [5, 7, 9, 10]  # vet, goal, erased gene, battery
TRACE = KEY + [14, 15]
SCREENS = {
    "identity": [5, 6, 7, 8, 10],
    "gene": [5, 7, 8, 10],
    "erased": KEY,
    "trace": TRACE,
    "trace_without_vet": TRACE[1:],
    "trace_and_product": TRACE + [11, 12, 13],
    "same_product": KEY + [11, 12, 13],
    "same_formula": KEY + [13],
    "no_jet_products": KEY + [16],
    "omit_mint_products": KEY + [17],
    "omit_nest": KEY + [18],
    "omit_ut": KEY + [19],
    "local": KEY + [20],
    "simple": KEY + [21],
}


def read(folder, rev):
    rows = []
    totals = dict(ops=0, hits=0, ns=0, calls=0, ford_hits=0, ford_lookups=0, unknown=0)
    files = {}
    for line in (folder / "run.log").read_text().splitlines():
        m = re.fullmatch(
            r"(\d+)-([\w-]+).bin ([.\d]+) (\w+) calls=(\d+) ops=(\d+) ford=(\d+)/(\d+) unknown=(\d+) traces=(\d+)",
            line,
        )
        if not m or int(m[1]) != rev:
            continue
        a = np.fromfile(folder / f"{rev}-{m[2]}.bin", dtype="<u8").reshape(-1, 22)
        assert len(a) == int(m[5])
        a = a[a[:, 0].argsort()]
        assert np.array_equal(a[:, 0], np.arange(1, len(a) + 1))
        assert (a[:, 1] >= a[:, 0]).all() and (a[:, 1] <= len(a)).all()
        a[:, :2] += totals["calls"]
        rows.append(a)
        files[m[2]] = dict(
            calls=len(a),
            vase=m[4],
            ops=int(m[6]),
            ford_hits=int(m[7]),
            ford_lookups=int(m[8]),
            mint_ops=cover(a, np.ones(len(a), dtype=bool))["ops"],
        )
        totals["calls"] += len(a)
        totals["hits"] += int(a[:, 4].sum())
        totals["ops"] += int(m[6])
        totals["ns"] += round(float(m[3]) * 1e9)
        totals["ford_hits"] += int(m[7])
        totals["ford_lookups"] += int(m[8])
        totals["unknown"] += int(m[9])
    assert len(files) == sum(
        int(line.split()[0]) == rev
        for line in (folder / "plan").read_text().splitlines()
    )
    totals["files"] = files
    return np.concatenate(rows), totals


def keys(rows, cols):
    return np.ascontiguousarray(rows[:, cols]).view("V" + str(8 * len(cols))).ravel()


def cover(rows, mask):
    # Each call owns [serial, last descendant]. Count its subtree only once.
    sub = rows[mask & (rows[:, 4] == 0)]
    if len(sub):
        outer = np.r_[True, sub[1:, 0] > np.maximum.accumulate(sub[:-1, 1])]
        sub = sub[outer]
    return dict(calls=len(sub), ops=int(sub[:, 2].sum()), ns=int(sub[:, 3].sum()))


def compare(folder, first, second, other=None):
    old, prev = read(folder, first)
    new, curr = read(other or folder, second)
    work = cover(new, np.ones(len(new), dtype=bool))
    assert work["ops"] <= curr["ops"]
    assert prev["unknown"] == curr["unknown"] == 0
    assert prev["files"].keys() == curr["files"].keys()
    metrics = {}
    for name, cols in SCREENS.items():
        mask = np.isin(keys(new, cols), keys(old, cols))
        metrics[name] = cover(new, mask)
        if name == "identity":
            identity = mask
        if name == "trace":
            metrics["identity_or_trace"] = cover(new, identity | mask)
            metrics["identity_and_trace"] = cover(new, identity & mask)
            hit = mask
        if name == "trace_and_product":
            metrics["changed_product"] = cover(new, hit & ~mask)
    return dict(before=prev, after=curr, mint=work, screens=metrics)


if __name__ == "__main__":
    base = Path(sys.argv[1])
    cases = {
        "rail": ("rail", 2, 3),
        "types": ("types", 3, 4),
        "groups": ("groups", 4, 5),
        "scope": ("scope", 5, 6),
        "body": ("body", 7, 8),
        "docket": ("docket", 8, 9),
        "normshift": ("normshift", 6, 7),
        "one_literal": ("small", 7, 8),
        "shift": ("shift", 6, 7),
        "library": ("short", 6, 7),
        "cold": ("cold6", 6, 7, base / "cold7"),
        "control": ("cold6", 6, 6, base / "cold6b"),
        "normalized": ("norm6", 6, 7, base / "norm7"),
    }
    result = {}
    for tag in sys.argv[2:] or cases:
        folder, *args = cases[tag]
        data = result[tag] = compare(base / folder, *args)
        denom = data["mint"]
        summary = {
            k: round(100 * v["ops"] / denom["ops"], 2)
            for k, v in data["screens"].items()
        }
        print(
            tag,
            denom["ops"],
            "time%",
            round(100 * data["screens"]["trace"]["ns"] / denom["ns"], 2),
            "unknown",
            data["after"]["unknown"],
            summary,
            file=sys.stderr,
        )
    if len(sys.argv) == 2:
        for rev, side in ((6, "before"), (7, "after")):
            _, plain = read(base / "plain", rev)
            other = result["shift"][side]
            assert plain["ops"] == other["ops"]
            assert all(
                v["vase"] == other["files"][k]["vase"]
                and v["ops"] == other["files"][k]["ops"]
                for k, v in plain["files"].items()
            )
            result["shift"][side]["untraced_ns"] = plain["ns"]
        assert result["control"]["mint"] == result["control"]["screens"]["trace"]
    print(json.dumps(result, indent=2))
