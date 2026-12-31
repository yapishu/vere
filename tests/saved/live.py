"""Exercise graceful shutdown and restart on a fresh fake ship."""

import argparse
import os
from pathlib import Path
import re
import signal
import subprocess
import time


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    parser.add_argument("pill", type=Path, help="local brass pill")
    parser.add_argument("output", type=Path, help="directory to create")
    args = parser.parse_args()
    os.umask(0o077)
    args.output.mkdir()
    pier = args.output.resolve() / "zod"
    index = pier / ".urb/chk/sole.test"
    env = {k: v for k, v in os.environ.items() if not k.startswith("SOLE_")}
    env.update(SOLE_LOAD="id", SOLE_SAVE="id")
    event = None
    for trial in range(3):
        command = [args.binary.resolve(), "--no-dock", "-t", "-L", "-b",
                   "127.0.0.1", "--loom", "32"]
        if not trial:
            command.extend(["-F", "zod", "-B", args.pill.resolve(), "-c"])
        log = args.output / f"boot-{trial}.log"
        with log.open("xb") as out, subprocess.Popen(
            [*command, pier], stdout=out, stderr=subprocess.STDOUT,
            env=env, cwd=args.output, start_new_session=True,
        ) as proc:
            try:
                deadline = time.monotonic() + 180
                while proc.poll() is None and time.monotonic() < deadline:
                    if re.search(rb"pier \(\d+\): live", log.read_bytes()):
                        break
                    time.sleep(0.1)
                else:
                    raise RuntimeError(f"ship did not go live, see {log}")
                time.sleep(2)
                proc.terminate()
                if proc.wait(timeout=60):
                    raise RuntimeError(f"shutdown failed, see {log}")
            finally:
                if proc.poll() is None:
                    os.killpg(proc.pid, signal.SIGKILL)
                    proc.wait()
        data = log.read_bytes()
        if event and b"SOLE hit event=" + event + b" " not in data:
            raise RuntimeError(f"no hit at the saved event, see {log}")
        saves = re.findall(rb"SOLE wrote event=(\d+) ", data)
        if len(saves) != 1 or not index.is_file():
            raise RuntimeError(f"expected one index on shutdown, see {log}")
        event = saves[0]
        for line in data.splitlines():
            if line.startswith(b"SOLE "):
                print(line.decode(), flush=True)


if __name__ == "__main__":
    main()
