"""Validate the published rows and print balanced averages across CPU placements."""

import csv
import json
from collections import Counter, defaultdict
from pathlib import Path
from statistics import mean

BASE = Path(__file__).resolve().parent / "data"
SIZES = (50000, 100000, 200000)


def read(name):
    with (BASE / (name + ".csv")).open() as f:
        return list(csv.DictReader(f))


def vm():
    cases = defaultdict(lambda: defaultdict(list))
    for r in read("vm"):
        assert (r["agents"], r["exit"], r["oom"]) == ("25", "0", "0")
        assert (
            abs(float(r["total_s"]) - float(r["commit_s"]) - float(r["activation_s"]))
            < 0.002
        )
        backend, ram, b, task = r["backend"], int(r["ram_mib"]), r["build"], r["task"]
        n = int(r["entries"])
        swap = int(r["swap_mib"])
        assert swap in {0, 2048}
        if not swap:
            assert (ram, backend) == (2048, "nvme")
            assert all(
                float(r[key]) == 0
                for key in (
                    "guest_swap_in_mib",
                    "guest_swap_out_mib",
                    "guest_peak_swap_mib",
                )
            )
        assert 0 < float(r["worker_peak_mib"]) <= ram
        assert 0 < float(r["guest_min_available_mib"]) <= ram
        assert 0 < float(r["guest_peak_anon_mib"]) <= ram
        if backend == "nvme":
            assert (
                b in ("stock", "default")
                and r["flag"] == "default"
                and ram in (2048, 4096)
            )
            assert n == (50000 if b == "stock" else 200000)
            b = "default pair" if swap else "no swap"
        else:
            assert r["flag"] == "-C" and backend == "tmpfs" and swap == 2048
        cases[ram, b, task][n].append(r)
    expected = {
        (ram, b, k)
        for ram in (1536, 2048)
        for b in ("stock", "packed", "warm", "default pair", "no swap")
        for k in ("update", "reinstall")
        if ram == 2048 or b in ("stock", "packed")
    } | {(4096, "default pair", k) for k in ("reinstall", "update")}
    assert set(cases) == expected
    print(
        "RAM / build / work / entries / wall seconds / CPU seconds / peak anonymous MiB / swap in MiB / out MiB / memory stalls s / wins vs 50k"
    )
    for (ram, b, k), sizes in sorted(cases.items()):
        disk = b in ("default pair", "no swap")
        assert set(sizes) == ({50000, 200000} if disk else set(SIZES))
        rounds = 4 if disk else 3
        cores = (
            Counter(
                {12: 2, 14: 2}
                if b == "no swap"
                else {16: 2, 18: 2}
                if ram == 2048
                else {17: 2, 19: 2}
            )
            if disk
            else Counter((2, 6, 10) if ram == 2048 else (0, 4, 8))
        )
        for limit, rows in sorted(sizes.items()):
            assert Counter(int(r["cpu"]) for r in rows) == cores
            assert sorted(int(r["run"]) for r in rows) == list(range(1, rounds + 1))
            avgs = [
                mean(float(r[f]) for r in rows)
                for f in (
                    "total_s",
                    "worker_cpu_s",
                    "guest_peak_anon_mib",
                    "guest_swap_in_mib",
                    "guest_swap_out_mib",
                    "guest_memory_full_s",
                )
            ]
            times = {r["run"]: float(r["total_s"]) for r in rows}
            if limit == 50000:
                base = times
            wins = sum(t < base[i] for i, t in times.items())
            print(
                ram,
                b,
                k,
                limit,
                *[f"{x:.2f}" for x in avgs],
                "-"
                if limit == 50000
                else f"{wins}/{rounds} ({(1 - sum(times.values()) / sum(base.values())) * 100:.1f}% saved)",
            )
    for key, group in cases.items():
        for i in range(1, 5 if key[1] in ("default pair", "no swap") else 4):
            cpus = [
                r["cpu"] for rows in group.values() for r in rows if int(r["run"]) == i
            ]
            assert len(set(cpus)) == len(group)


def profiles():
    raw = json.loads((BASE / "profiles.json").read_text())
    assert len(raw) == 16 and len(read("live")) == 22
    for file, mode, n in [
        ("pc", "pc", 4),
        ("axis", "axes", 4),
        ("detail", "detail", 8),
    ]:
        rows = read(file)
        assert len(rows) == n
        for row in rows:
            key = "-".join((mode, row["task"], row["entries"], row["run"]))
            stats = raw[key]
            assert stats["samples"] == int(row["samples"])
            if mode == "pc":
                assert all(
                    int(row[k]) == count for k, count in stats["categories"].items()
                )
            if mode == "axes":
                assert int(row["interpreter"]) == stats["by_func"]["_n_burn"]
                assert int(row["direct"]) == sum(stats["depth"].values())
    for r in read("pc"):
        names = (
            "axis bytecode references allocation tables hash equality other".split()
            + ["take/sole", "jet dispatch", "jet bodies"]
        )
        assert sum(int(r[k]) for k in names) == int(r["samples"])
    for r in read("detail"):
        assert int(r["entries"]) == int(r["largest_cache"])
        assert int(r["offers"]) - int(r["skips"]) >= int(r["evictions"])
    for r in read("axis"):
        assert (
            int(r["interpreter"]) + int(r["fine"])
            <= int(r["direct"])
            <= int(r["u3r_at"])
            <= int(r["samples"])
        )

    def subset(name, case):
        return [r for r in read(name) if r["task"] == case]

    for case in ("install", "shared"):
        live = {}
        for n in SIZES:
            runs = [
                r
                for r in subset("live", case)
                if int(r["entries"]) == n and r["series"] == "sweep"
            ]
            assert sorted(int(r["run"]) for r in runs) == [3, 4, 5]
            live[n] = mean(float(r["total_s"]) for r in runs)
        print(
            case, "seconds at 50k / 100k / 200k", *[round(x, 2) for x in live.values()]
        )
        for f, num, den in [
            ("pc", "axis", "samples"),
            ("pc", "references", "samples"),
            ("pc", "bytecode", "samples"),
            ("axis", "interpreter", "direct"),
        ]:
            rows = subset(f, case)
            assert len(rows) == 2 and {r["sample_us"] for r in rows} == {"1700", "2700"}
            print(
                case,
                num,
                den,
                round(mean(100 * int(r[num]) / int(r[den]) for r in rows), 2),
            )


def desks():
    rows = read("desks")
    assert len(rows) == 40
    for desk, agents in {"jars": 1, "harness": 3, "groups": 25}.items():
        times = {}
        for b in ("stock", "default"):
            trials = [r for r in rows if r["desk"] == desk and r["build"] == b]
            rounds = [1, 4, 5, 8] if desk == "groups" else list(range(1, 9))
            assert [int(r["run"]) for r in trials] == rounds
            assert all(int(r["agents"]) == agents for r in trials)
            assert Counter(int(r["cpu"]) for r in trials) == Counter(
                {0: len(rounds) // 2, 4: len(rounds) // 2}
            )
            times[b] = [float(r["total_s"]) for r in trials]
            print(
                desk,
                b,
                "seconds",
                round(mean(times[b]), 3),
                "worker peak MiB",
                round(mean(float(r["worker_peak_mib"]) for r in trials), 2),
            )
        a, c = times["stock"], times["default"]
        print(
            desk,
            "time saved",
            round(100 * (1 - sum(c) / sum(a)), 1),
            "%",
            "pairs won",
            sum(u < v for u, v in zip(c, a, strict=True)),
        )


def replay():
    rows = read("replay")
    assert len(rows) == 8 and all(int(r["events"]) == 16384 for r in rows)
    for build in ("stock", "default"):
        trials = [r for r in rows if r["build"] == build]
        assert [int(r["round"]) for r in trials] == [1, 2, 3, 4]
        print(
            build, "replay seconds", round(mean(float(r["wall_s"]) for r in trials), 3)
        )
    for b in ("stock", "default"):
        assert sorted(r["flags"] for r in read("options") if r["build"] == b) == [
            "",
            "--memo-cache-limit 100000",
            "-C 0",
            "-C 50000",
            "-M 40000",
        ]
    for r in read("options"):
        opt = r["flags"].split()
        if opt and opt[0] in ("-C", "--memo-cache-limit"):
            assert r["temporary"] == opt[1]
        else:
            assert int(r["temporary"]) == (50000 if r["build"] == "stock" else 200000)
        assert int(r["persistent"]) == (40000 if "-M" in opt else 50000)
    mapping = read("mapping")
    assert len(mapping) == 2 and {r["build"] for r in mapping} == {"stock", "default"}
    for r in mapping:
        assert (r["vm_mib"], r["swap_mib"], r["overcommit"], r["loom"]) == (
            "2048",
            "0",
            "0",
            "31",
        )
        assert (r["phase"], r["mapping_failed"], r["oom"], r["exit"]) == (
            "boot",
            "1",
            "0",
            "1",
        )
    assert len(read("stress")) == 5 and all(r["oom"] == "1" for r in read("stress"))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("run with assertions enabled")
    vm()
    profiles()
    desks()
    replay()
