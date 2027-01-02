"""Test the Admin edit at three capacity limits on one physical core."""

import argparse
import json
from pathlib import Path
import shutil
import subprocess
import sys

p = argparse.ArgumentParser(description=__doc__)
p.add_argument("base", type=Path)
p.add_argument("test", type=Path)
p.add_argument("work", type=Path)
p.add_argument("admin", type=Path, help="output of live.py --role")
p.add_argument("out", type=Path)
p.add_argument("cpu", type=int)
a = p.parse_args()
a.out.mkdir()
builds = [(a.base, 50000), (a.base, 100000), (a.base, 200000), (a.test, 50000)]
order = [[0, 1, 3, 2], [1, 2, 0, 3], [2, 3, 1, 0], [3, 0, 2, 1]]
with (a.out / "capacity.jsonl").open("x") as times:
    for trial, ids in enumerate(order, 1):
        for position, index in enumerate(ids, 1):
            binary, limit = builds[index]
            dest = a.out / f"{trial}-{position}"
            record = json.loads(
                subprocess.check_output(
                    [
                        sys.executable,
                        "-B",
                        a.work / "tests/squash/groups.py",
                        binary,
                        a.admin / "r2/zod",
                        a.work / "bundle/groups",
                        dest,
                        str(a.cpu),
                        "update",
                        "--sand",
                        "4",
                        "--temporary-cache-size",
                        str(limit),
                    ]
                )
            )
            assert record["agents"] == 25 and record["init"] == "[0 %avow 0 %noun 0 0]"
            label = "base" if index < 3 else "test"
            print(
                json.dumps(
                    dict(
                        trial=trial,
                        position=position,
                        build=label,
                        limit=limit,
                        **record,
                    )
                ),
                file=times,
                flush=True,
            )
            print(
                trial,
                label,
                limit,
                round(record["wall_s"], 2),
                record["worker_cpu_s"],
                record["worker_peak_kib"],
                flush=True,
            )
            shutil.rmtree(dest / "zod")
