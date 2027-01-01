"""Run three implementations per padding with balanced core assignments."""

from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import json
import subprocess
import sys

root = Path(sys.argv[1]).resolve()
driver = Path(sys.argv[2]).resolve()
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
    (root / f"trial-{rnd}-{key}-{cpu}.json").write_text(json.dumps(row))
    print(rnd, key, cpu, round(result["wall_s"], 3), flush=True)


with ThreadPoolExecutor(6) as pool:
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
