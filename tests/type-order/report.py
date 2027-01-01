"""Summarize actual rebuilds, cold divergence and the same-kernel output check."""

from pathlib import Path
import hashlib
import json
import re
import sys
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "lemmas"))
from analyze import compare, read  # noqa: E402

base = Path(sys.argv[1])


def divergence(folder):
    a, b = [
        np.memmap(
            folder / f"r{i}" / f"{i}-lib-search.bin.events", dtype="<u4", mode="r"
        ).reshape(-1, 4)
        for i in [6, 7]
    ]
    n = min(len(a), len(b))
    diff = (a[:n, 1:] != b[:n, 1:]).any(axis=1)
    first = int(np.flatnonzero(diff)[0])
    decision = int(np.flatnonzero(diff & (a[:n, 1] < 7))[0])

    def describe(i):
        return dict(
            index=i,
            jets=[x[i, 3].tobytes().rstrip(b"\0").decode() for x in (a, b)],
            tags=[int(x[i, 1]) for x in (a, b)],
            values=[int(x[i, 2]) for x in (a, b)],
        )

    return dict(first=describe(first), decision=describe(decision))


def screen(folder, rev):
    trial = compare(folder, rev - 1, rev)
    total = trial["mint"]["ops"]
    s = trial["screens"]
    return dict(
        ops=trial["after"]["ops"],
        mint_ops=total,
        trace_ops=s["trace"]["ops"],
        trace_pct=round(100 * s["trace"]["ops"] / total, 4),
        no_jet_products_pct=round(100 * s["no_jet_products"]["ops"] / total, 4),
        cpu_s=round(trial["after"]["ns"] / 1e9, 4),
    )


def check_outputs():
    hashes = {}
    for case, count in [("lib", 3), ("shift", 12)]:
        originals = list((base / "base" / case).glob("*.jam"))
        assert len(originals) == count
        for path in sorted(originals):
            content = path.read_bytes()
            assert content == (base / "model" / case / path.name).read_bytes()
            for mode in ("base", "model", "hoon"):
                raw = base / mode / case / path.name
                masked = base / (mode + "-canon") / case / path.name
                assert raw.read_bytes() == masked.read_bytes()
            hashes[path.name] = hashlib.sha256(content).hexdigest()
    return hashes


def check_set():
    a, b = [
        [p.read_bytes() for p in sorted((base / f"putdump{i}").glob("member-*.jam"))]
        for i in (6, 7)
    ]
    assert len(a) == 2 and a[0] != a[1] and a == b[::-1]
    for i in (6, 7):
        assert "in:put scope=2" in (base / f"putdump{i}" / "run.log").read_text()
    return [hashlib.sha256(x).hexdigest() for x in a]


if len(sys.argv) > 2:
    event = divergence(base / "model-canon")["first"]
    assert set(event["jets"]) <= {"put", "iput"}
    print(event["index"])
    sys.exit()

results = dict(
    same_kernel_vases=check_outputs(),
    reversed_set_members=check_set(),
    screens={},
    first_differences={},
    library_cpu_s={},
)
for kind in ["base", "model", "hoon"]:
    for suffix in ["", "-mask", "-canon", "-put"]:
        if suffix == "-put" and kind == "hoon":
            continue
        name = kind + suffix
        folder = base / name
        if suffix in ["-canon", "-put"]:
            results["first_differences"][name] = divergence(folder)
        data = results["screens"][name] = {}
        for trial in ["lib", "shift"] if suffix in ["", "-canon"] else ["lib"]:
            for rev, edit in [(7, "comment"), (8, "literal")]:
                data[trial + "_" + edit] = screen(folder / trial, rev)
    if kind != "model":
        results["library_cpu_s"][kind] = {}
        for rev in [6, 7, 8]:
            runs = [read(base / f"{kind}-timing-{i}", rev)[1] for i in range(1, 4)]
            traced = read(base / kind / "lib", rev)[1]
            for r in runs:
                assert r["ops"] == traced["ops"]
                assert (
                    r["files"]["lib-search"]["vase"]
                    == traced["files"]["lib-search"]["vase"]
                )
            results["library_cpu_s"][kind][rev] = [r["ns"] / 1e9 for r in runs]
results["model_library_taps"] = [
    dict(taps=int(n), reordered=int(m))
    for n, m in re.findall(
        r"nest taps=(\d+) reordered=(\d+)", (base / "model/lib/run.log").read_text()
    )
]
results["app_timing"] = {}
for kind in ("base", "hoon"):
    data = results["app_timing"][kind] = {}
    for rev in (6, 7, 8):
        timed = read(base / f"{kind}-app-time", rev)[1]
        traced = read(base / kind / "shift", rev)[1]
        assert timed["ops"] == traced["ops"]
        assert all(
            timed["files"][key]["vase"] == row["vase"]
            for key, row in traced["files"].items()
        )
        data[rev] = {
            "cpu_s": timed["ns"] / 1e9,
            "ops": timed["ops"],
            "apps": {key: row["ops"] for key, row in timed["files"].items()},
        }
print(json.dumps(results, indent=2))
