"""Run a sequence of revision:path scries on a private copy of a stopped fake zod."""

import os
from pathlib import Path
import shutil
import subprocess
import sys

binary, seed, trial, cpu, *plan = sys.argv[1:]
trial = Path(trial).resolve()
trial.mkdir()
shutil.copytree(seed, trial / "zod")
with (trial / "plan").open("w") as f:
    for pair in plan:
        rev, path = pair.split(":")
        print(int(rev), path, file=f)
with (trial / "run.log").open("wb") as log:
    subprocess.run(
        [
            "taskset",
            "-c",
            cpu,
            Path(binary).resolve(),
            "grab",
            "--no-demand",
            trial / "zod",
        ],
        env=dict(os.environ, FORD_TRIAL="1"),
        cwd=trial,
        stdout=log,
        stderr=subprocess.STDOUT,
        check=True,
    )
