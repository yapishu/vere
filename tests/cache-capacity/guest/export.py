"""Export measurements and check that each task has a single Groups init result."""

import csv
import json
import os
import sys
from collections import defaultdict
from pathlib import Path

D = Path(os.environ["CAPACITY_LAB"]).resolve()


def mib(x):
    return round(x / 2**20, 3)


def ms(x):
    return round(x, 3)


def export():
    rows = []
    digests = defaultdict(set)
    for file in sorted((D / "guests").glob("*/stats.json")):
        v = json.loads(file.read_text())
        assert v["ok"], file
        j = v["job"]
        first, last = v["start"], v["end"]
        assert j["after"] == 25 and j["before"] == (24 if v["mode"] == "update" else 0)
        assert j["init_ok"] and j["revision_ok"] and j["exit"] == 0 and j["ok"]
        assert j["persistent"] == 50000 and j["loom"] == 31
        assert last["oom_kill"] == 0 and first["SwapUsed"] == 0
        assert j["temporary"] == (
            v["size"] or (200000 if v["build"] == "default" else 50000)
        )
        digests[v["mode"]].add(j["init_digest"])
        p = j["marks"]
        c, e = p["commit"], p["verify"]
        assert (
            c["t"]
            < p["activate"]["t"]
            < e["t"]
            <= p["verified"]["t"]
            <= p["shutdown"]["t"]
            <= p["end"]["t"]
        )

        def delta(k):
            return last[k] - first[k]

        def phase_delta(k):
            return e["worker"][k] - c["worker"][k]

        def swap(k):
            return round(delta(k) / 256, 3)

        def seconds(k):
            return round(delta(k) / 1e6, 4)

        def mark_swap(k, label):
            if label in v["marks"]:
                return round((v["marks"][label][k] - first[k]) / 256, 3)
            return ""

        physical = v.get("physical", False)
        rows.append(
            dict(
                backend="nvme" if physical else "tmpfs",
                ram_mib=v["mem"],
                swap_mib=round(first["SwapTotal"] / 1024),
                run=v["round"],
                cpu=v["cpu"],
                task="reinstall" if v["mode"] == "install" else "update",
                build=v["build"],
                entries=j["temporary"],
                flag="default" if physical else "-C",
                total_s=ms(v["wall"]),
                commit_s=ms(p["activate"]["t"] - c["t"]),
                activation_s=ms(e["t"] - p["activate"]["t"]),
                worker_cpu_s=ms(v["cpu_s"]),
                worker_major_faults=phase_delta("major"),
                worker_read_mib=mib(phase_delta("read")),
                worker_peak_mib=mib(e["worker"]["peak"]),
                guest_peak_anon_mib=ms(v["peak"]["all"]["AnonPages"] / 1024),
                guest_min_available_mib=ms(v["peak"]["all"]["MemAvailable"] / 1024),
                guest_peak_swap_mib=ms(v["peak"]["all"]["SwapUsed"] / 1024),
                guest_swap_in_mib=swap("pswpin"),
                guest_swap_out_mib=swap("pswpout"),
                guest_memory_full_s=seconds("memory_full"),
                guest_io_full_s=seconds("io_full"),
                guest_major_faults=delta("pgmajfault"),
                guest_data_read_mib=mib(delta("read")),
                guest_data_written_mib=mib(delta("write")),
                swap_in_at_commit_mib=mark_swap("pswpin", "commit"),
                swap_out_at_commit_mib=mark_swap("pswpout", "commit"),
                swap_in_at_activation_mib=mark_swap("pswpin", "activate"),
                swap_out_at_activation_mib=mark_swap("pswpout", "activate"),
                swap_in_at_check_mib=mark_swap("pswpin", "verify"),
                swap_out_at_check_mib=mark_swap("pswpout", "verify"),
                job_s=ms(p["end"]["t"]),
                agents=j["after"],
                exit=j["exit"],
                oom=last["oom_kill"],
            )
        )
    print(
        "VM",
        len(rows),
        "distinct init answers",
        {k: len(v) for k, v in digests.items()},
        file=sys.stderr,
    )
    assert rows and all(len(d) == 1 for d in digests.values())
    writer = csv.DictWriter(sys.stdout, fieldnames=list(rows[0]), lineterminator="\n")
    writer.writeheader()
    writer.writerows(rows)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("run with assertions enabled")
    export()
