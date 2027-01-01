"""Replay the same event range with balanced core assignments."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import json
import subprocess
import sys

cli = argparse.ArgumentParser(description=__doc__)
cli.add_argument("directory", type=Path)
cli.add_argument("driver", type=Path)
cli.add_argument(
    "--lto", action="store_true", help="two versions with all offsets in every round"
)
args = cli.parse_args()
root = args.directory.resolve()
driver = args.driver.resolve()
variants = ("warm", "packed", "out")
cores = ((0, 4, 12), (2, 6, 14))


def trial(job):
    rnd, pad, v, cpu = job
    key = f"{v}-{pad}"
    raw = subprocess.check_output(
        [
            sys.executable,
            "-B",
            driver,
            root / key,
            root / "seed",
            str(cpu),
            "95002",
            "111385",
        ]
    )
    result = json.loads(raw)
    assert result["events"] == 16384 and cpu == result["cpu"]
    row = dict(round=rnd, variant=v, pad=pad, **result)
    series = "trial"
    if args.lto:
        series = "plain" if pad == "plain" else "matrix"
    with (root / f"{series}-{rnd}-{key}-{cpu}.json").open("x") as out:
        json.dump(row, out)
    print(rnd, key, cpu, round(result["wall_s"], 3), flush=True)


def run_lto(pool):
    versions = ("warm", "packed")
    for rnd in range(2):
        jobs = [(rnd, "plain", versions[(j + rnd) % 2], 2 * j) for j in range(6)]
        list(pool.map(trial, jobs))

    # Swap within each adjacent pair of cores, then advance by two.
    # Every binary sees all eight cores, with all paddings in every round.
    for rnd in range(8):
        jobs = []
        for p in range(4):
            for side, v in enumerate(versions):
                slot = 2 * ((p + rnd // 2) % 4) + (side ^ (rnd % 2))
                jobs.append((rnd, 16 * p, v, 2 * slot))
        assert len(set(job[-1] for job in jobs)) == 8
        list(pool.map(trial, jobs))


def run_three_way(pool):
    # Each variant for a given pad visits the same three physical cores.
    for rnd, (a, b) in enumerate(
        [
            (0, 32),
            (16, 48),
            (48, 0),
            (32, 16),
            (0, 32),
            (16, 48),
            ("plain", "plain"),
            ("plain", "plain"),
            ("plain", "plain"),
        ]
    ):
        jobs = []
        for lane, pad in enumerate((a, b)):
            cpus = cores[lane if pad == "plain" else int(pad >= 32)]
            shift = rnd % 3 if pad == "plain" else rnd // 2
            for j, v in enumerate(variants):
                jobs.append((rnd, pad, v, cpus[(shift + j) % 3]))
        assert len(set(job[-1] for job in jobs)) == 6
        list(pool.map(trial, jobs))


with ThreadPoolExecutor(8 if args.lto else 6) as workers:
    if args.lto:
        run_lto(workers)
    else:
        run_three_way(workers)
