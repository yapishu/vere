"""Compare two release binaries on independent copies of the same fake ship."""

import argparse
import concurrent.futures
import json
from pathlib import Path
import shutil
import subprocess
import sys


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("base", type=Path)
    p.add_argument("test", type=Path)
    p.add_argument("work", type=Path, help="fixture assembly")
    p.add_argument("fresh", type=Path, help="stopped fake zod without Groups")
    p.add_argument("regular", type=Path, help="result of live.py for the main series")
    p.add_argument("admin", type=Path, help="result of live.py --role")
    p.add_argument("out", type=Path)
    p.add_argument("--cores", type=int, nargs=2, required=True)
    p.add_argument("--rounds", type=int, default=4)
    p.add_argument("--limits", type=int, nargs=2, metavar=("BASE", "TEST"))
    p.add_argument(
        "--cases",
        nargs="+",
        default=["admin", "log", "search", "comment", "docket", "shared", "install"],
    )
    p.add_argument("--keep", action="store_true", help="keep the disposable copies")
    a = p.parse_args()
    versions = {"search": 3, "log": 4, "comment": 5, "docket": 6, "shared": 7}
    assert a.cores[0] != a.cores[1] and a.rounds > 0
    other = {"harness": 3, "hits": 2, "jars": 1}
    assert set(a.cases) <= set(versions) | {"admin", "install"} | set(other)
    a.out.mkdir()

    def run(label, binary, cpu, case, r):
        dest = a.out / f"{case}-{r}-{label}"
        src = (
            a.fresh
            if case == "install"
            else (a.admin if case == "admin" else a.regular) / "r2/zod"
        )
        name = case if case in other else "groups"
        desk = (
            a.regular / f"desk-{versions[case]}"
            if case in versions
            else a.work / "bundle" / name
        )
        mode = "install" if case == "install" or case in other else "update"
        cache = []
        if a.limits:
            limit = a.limits[0 if label == "base" else 1]
            cache = ["--temporary-cache-size", str(limit)]
        row = json.loads(
            subprocess.check_output(
                [
                    sys.executable,
                    "-B",
                    a.work / "tests/squash/groups.py",
                    binary,
                    src,
                    desk,
                    dest,
                    str(cpu),
                    mode,
                    "--sand",
                    "4",
                    "--name",
                    name,
                    *cache,
                ]
            )
        )
        assert row["agents"] == other.get(case, 25)
        if name == "groups":
            assert row["init"] == "[0 %avow 0 %noun 0 0]"
        if a.limits:
            row["limit"] = limit
        return dict(case=case, trial=r, build=label, **row)

    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        with (a.out / "times.jsonl").open("x") as log:
            labels = [("base", a.base), ("test", a.test)]
            for r in range(1, a.rounds + 1):
                for i, case in enumerate(a.cases):
                    jobs = [
                        pool.submit(
                            run, key, exe, a.cores[(i + r + j - 1) % 2], case, r
                        )
                        for j, (key, exe) in enumerate(labels)
                    ]
                    rows = [f.result() for f in jobs]
                    for row in rows:
                        print(json.dumps(row), file=log, flush=True)
                    print(
                        case,
                        r,
                        *(
                            (
                                round(x["wall_s"], 3),
                                x["worker_cpu_s"],
                                x["worker_peak_kib"],
                            )
                            for x in rows
                        ),
                        flush=True,
                    )
                    if not a.keep:
                        for key, _ in labels:
                            shutil.rmtree(a.out / f"{case}-{r}-{key}" / "zod")


if __name__ == "__main__":
    main()
