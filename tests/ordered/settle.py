"""Give the bundled fake ship time to finish its background fetch."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import time

p = argparse.ArgumentParser(description=__doc__)
p.add_argument("binary", type=Path)
p.add_argument("seed", type=Path)
p.add_argument("out", type=Path)
p.add_argument("cpu", type=int)
args = p.parse_args()
out = args.out.resolve()
out.mkdir()
pier = out / "pier"
shutil.copytree(args.seed, pier)
port = 48600 + args.cpu * 3
cmd = ["taskset", "-c", str(args.cpu), args.binary.resolve(),
       "--loom", "33", "--sand-zone", "4", "-t", "-L", "--no-dock",
       "-b", "127.0.0.1", "-p", str(port), "--http-port", str(port+1),
       "--https-port", str(port+2), pier]
with (out / "ship.log").open("w") as log:
    proc = subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT,
                            env=dict(os.environ, U3_MEASURE="1"))
    try:
        limit = time.monotonic() + 90
        while not (pier / ".urb/conn.sock").is_socket():
            if proc.poll() is not None or time.monotonic() > limit:
                raise RuntimeError("ship startup")
            time.sleep(.1)
        time.sleep(20)
        if proc.poll() is not None:
            raise RuntimeError("unexpected exit")
    finally:
        proc.terminate()
        proc.wait(timeout=120)
for log in (pier / ".urb/measure").glob("measure-*.log"):
    print(*[line for line in log.read_text().splitlines() if line.startswith(("v i ", "S "))])
    log.rename(out / log.name)
