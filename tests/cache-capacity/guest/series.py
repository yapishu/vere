"""Pair the three limits on separate guests and rotate them across CPU cores."""

import json
from concurrent.futures import ThreadPoolExecutor

from compare import J, run


def series(mem, cpus, rounds, versions=("stock", "warm", "packed"), tag="vm"):
    assert len(cpus) == 3
    jobs = []
    for i in range(rounds):
        for j in range(len(versions)):
            build = versions[(j + i) % len(versions)]
            for k in range(2):
                mode = ("update", "install")[(i + j + k) % 2]
                row = []
                for x, limit in enumerate([50000, 100000, 200000]):
                    name = f"{tag}-{mem}-{i + 1}-{build}-{mode}-{limit // 1000}"
                    core = cpus[(x + i) % 3]
                    row.append((name, mode, build, limit, core, mem, 31, i + 1))
                jobs.append(row)
    with ThreadPoolExecutor(max_workers=3) as pool:
        for row in jobs:
            futures = []
            for args in row:
                out = J / args[0] / "stats.json"
                if out.exists():
                    assert json.loads(out.read_text())["ok"]
                    continue
                futures.append(pool.submit(run, *args))
            results = [f.result() for f in futures]
            assert all(r["ok"] for r in results)


def physical(cpus, rounds, label):
    mem = 4096 if label == "disk4" else 2048
    assert len(cpus) == 2
    with ThreadPoolExecutor(max_workers=2) as pool:
        for i in range(rounds):
            for j in range(2):
                case = ("update", "install")[(i + j) % 2]
                jobs = []
                for x, build in enumerate(("stock", "default")):
                    core = cpus[(x + i) % 2]
                    name = f"{label}-{i + 1}-{build}-{case}"
                    if (J / name / "stats.json").is_file():
                        assert json.loads((J / name / "stats.json").read_text())["ok"]
                        continue
                    jobs.append(
                        pool.submit(
                            run,
                            name,
                            case,
                            build,
                            0,
                            core,
                            mem,
                            31,
                            i + 1,
                            True,
                            label != "noswap",
                            label == "noswap",
                        )
                    )
                results = [job.result() for job in jobs]
                assert all(r["ok"] for r in results)


if __name__ == "__main__":
    import argparse

    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("mode", choices=["matrix", "headroom", "disk", "disk4", "noswap"])
    cli.add_argument("cpus", type=int, nargs="+")
    cli.add_argument("--rounds", type=int)
    args = cli.parse_args()
    if len(set(args.cpus)) != len(args.cpus) or any(c < 0 for c in args.cpus):
        cli.error("supply distinct CPUs")
    if args.rounds is not None and args.rounds < 1:
        cli.error("supply a positive number of rounds")
    if args.mode in ("disk", "disk4", "noswap"):
        physical(args.cpus, args.rounds or 4, args.mode)
    elif args.mode == "matrix":
        series(2048, args.cpus, args.rounds or 3)
    else:
        series(1536, args.cpus, args.rounds or 3, ("stock", "packed"))
