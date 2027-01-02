"""Collect successful live timings and sampler counts in CAPACITY_LAB/pc/data."""

import csv
import json

from measure import P


def write(name, rows):
    if not rows:
        return
    with (P / "data" / name).open("w") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(rows[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def ms(value):
    return round(value, 3)


def export():
    runs = []
    pc = []
    fine = []
    axis = []
    meta = {}
    for file in sorted(P.glob("*/summary.json")):
        v = json.loads(file.read_text())
        assert (
            v["agents"] == 25
            and v["init"] == "[0 %avow 0 %noun 0 0]"
            and v["sand"] == 4
        )
        trial = v["iteration"]
        ver = v["version"]
        row = dict(
            task=v["case"],
            entries=v["limit"],
            run=trial,
            cpu=v["cpu"],
            total_s=ms(v["wall_s"]),
            worker_cpu_s=v["worker_cpu_s"],
            peak_worker_mib=ms(v["worker_peak_kib"] / 1024),
        )
        if ver == "plain":
            row["series"] = "control" if trial < 3 else "sweep"
            runs.append(row)
            continue
        f = file.parent / "analysis.json"
        a = json.loads(f.read_text())
        assert (
            v["unmatched"] == v["dropped"] == v["pending"] == v["straddle"] == 0
            and v["max_limit"] == v["limit"]
        )
        assert a["samples"] == v["samples"] and v["samples"] > 10000
        meta[file.parent.name] = a
        extra = dict(
            task=v["case"],
            entries=v["limit"],
            run=trial,
            cpu=v["cpu"],
            sample_us=v["sample_us"],
            worker_cpu_s=v["worker_cpu_s"],
            samples=a["samples"],
            calls=v["calls"],
        )
        if ver == "pc":
            assert sum(a["categories"].values()) == a["samples"]
            pc.append(
                {**extra, **{k: a["categories"][k] for k in sorted(a["categories"])}}
            )
        elif ver == "detail":
            fine.append(
                {
                    **extra,
                    **{
                        k: v[k]
                        for k in [
                            "hits",
                            "misses",
                            "offers",
                            "skips",
                            "evictions",
                            "largest_cache",
                            "ops",
                        ]
                    },
                }
            )
        elif ver == "axes":
            n = a["direct"]
            assert n == sum(a["depth"].values())
            axis.append(
                dict(
                    **extra,
                    u3r_at=a["axis_function"],
                    direct=n,
                    interpreter=a["by_func"]["_n_burn"],
                    fine=a["by_func"]["_cj_fine"],
                    top15=sum(a["axes"].values()),
                )
            )
        else:
            raise ValueError(ver)
    assert runs or meta
    (P / "data").mkdir(exist_ok=True)
    write("live.csv", runs)
    write("pc.csv", pc)
    write("detail.csv", fine)
    write("axis.csv", axis)
    (P / "data/profiles.json").write_text(json.dumps(meta, indent=2) + "\n")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("run with assertions enabled")
    export()
