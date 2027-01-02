"""Pair actual defaults on fresh fake ships using an unmodified Hoon kernel."""

import csv
import json
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

D = Path(os.environ["CAPACITY_LAB"]).resolve()
ROOT = D / "stock-kernel"
HELPER = D / "work/tests/squash/groups.py"
AGENTS = {"jars": 1, "harness": 3, "groups": 25}


def measure(driver, desk, build, core, n):
    folder = ROOT / f"{n}-{desk}-{build}"
    summary = folder / "summary.json"
    if summary.exists():
        result = json.loads(summary.read_text())
        assert result["cpu"] == core and result["name"] == desk
    else:
        print("start", folder.name, core, flush=True)
        folder.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=folder) as tmp:
            args = [
                sys.executable,
                "-B",
                driver,
                D / build,
                ROOT / "fresh",
                D / "work/bundle" / desk,
                Path(tmp) / "job",
                str(core),
                "install",
                "--sand",
                "4",
                "--name",
                desk,
            ]
            result = json.loads(subprocess.check_output(args, timeout=1300))
        assert result["name"] == desk and result["cpu"] == core
        assert result["agents"] == AGENTS[desk] and result["sand"] == 4
        if desk == "groups":
            assert result["init"] == "[0 %avow 0 %noun 0 0]"
        summary.write_text(json.dumps(result))
        print("end", folder.name, round(result["wall_s"], 2), flush=True)
    return dict(
        desk=desk,
        run=n,
        build=build,
        cpu=core,
        agents=result["agents"],
        total_s=round(result["wall_s"], 3),
        worker_cpu_s=result["worker_cpu_s"],
        worker_peak_mib=round(result["worker_peak_kib"] / 1024, 3),
    )


def main(a, b):
    assert a != b and (ROOT / "fresh/.urb/chk/image.bin").is_file()
    source = HELPER.read_text()
    assert source.count('"--loom", "33"') == 1
    assert source.count("proc.wait(timeout=120)") == 1
    source = source.replace('"--loom", "33"', '"--loom", "31"')
    source = source.replace(
        "proc.wait(timeout=120)", "assert proc.wait(timeout=120) == 0"
    )
    rows = []
    with tempfile.TemporaryDirectory(dir=ROOT) as temp, ThreadPoolExecutor(2) as pool:
        driver = Path(temp) / "groups.py"
        driver.write_text(source)
        desks = list(AGENTS)
        for i in range(8):
            ordered = desks[i % len(desks) :] + desks[: i % len(desks)]
            for desk in ordered:
                if desk == "groups" and i % 4 not in (0, 3):
                    continue
                pair = [
                    pool.submit(
                        measure, driver, desk, build, (a, b)[(x + i) % 2], i + 1
                    )
                    for x, build in enumerate(("stock", "default"))
                ]
                rows.extend(job.result() for job in pair)
    with (ROOT / "desks.csv").open("w") as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("run with assertions enabled")
    main(*map(int, sys.argv[1:]))
