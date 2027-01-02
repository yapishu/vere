"""Try both defaults in a swapless guest under Linux's normal mapping policy."""

import argparse
import csv

import compare


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("cpus", nargs=2, type=int)
    args = cli.parse_args()
    target = compare.D / "mapping"
    target.mkdir()
    with (target / "mapping.csv").open("x") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(
            (
                "build",
                "vm_mib",
                "memtotal_kib",
                "swap_mib",
                "overcommit",
                "loom",
                "phase",
                "mapping_failed",
                "oom",
                "exit",
            )
        )
        for core, b in zip(args.cpus, ("stock", "default"), strict=True):
            v = compare.run(
                f"mapping-{b}",
                "update",
                b,
                0,
                core,
                physical=True,
                with_swap=False,
                allow_loom=False,
                output_dir=target,
            )
            j = v["job"]
            w.writerow(
                (
                    b,
                    v["mem"],
                    v["start"]["MemTotal"],
                    v["start"]["SwapTotal"] // 1024,
                    j["overcommit"],
                    j["loom"],
                    j.get("failure", j["phase"]),
                    int(j.get("mapping_failed", False)),
                    v["end"]["oom_kill"],
                    j["exit"],
                )
            )
            if not (v["ok"] or j.get("mapping_failed")):
                raise RuntimeError("unexpected failure " + b)
    print((target / "mapping.csv").read_text(), end="")


if __name__ == "__main__":
    main()
