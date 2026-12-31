"""Exercise a one-use sidecar on a fresh, private copy of a stopped test pier."""

import os
from pathlib import Path
import random
import shutil
import signal
import subprocess
import sys
import time


def main(binary, source, output, event):
    os.umask(0o077)
    output.mkdir()
    pier = output / "pier"
    shutil.copytree(source, pier)
    index = pier / ".urb/chk/sole.test"
    temp = index.with_name("sole.tmp")
    rng = random.Random(31)

    def start(tag, end, save=False, jam=False):
        env = {k: v for k, v in os.environ.items() if not k.startswith("SOLE_")}
        env["SOLE_LOAD"] = "stat"
        if save:
            env["SOLE_SAVE"] = "stat"
        if jam:
            env["SOLE_JAM"] = str(output / "state.jam")
        with (output / tag).open("xb") as log:
            return subprocess.Popen(
                [binary, "play", "-y", "--loom", "32", "-n", str(end), pier],
                env=env, stdout=log, stderr=subprocess.STDOUT,
            )

    def check(tag, end, save=False, jam=False):
        proc = start(tag, end, save, jam)
        if proc.wait() or b"SOLE walk " not in (output / tag).read_bytes():
            raise RuntimeError(tag)
        if index.exists() != save or temp.exists():
            raise RuntimeError(f"unexpected cache files after {tag}")

    def interrupt(proc, ready):
        deadline = time.monotonic() + 60
        try:
            while proc.poll() is None and time.monotonic() < deadline:
                if ready():
                    proc.kill()
                    break
                time.sleep(0.0005)
        finally:
            if proc.poll() is None:
                proc.kill()
        if proc.wait() != -signal.SIGKILL or time.monotonic() >= deadline:
            raise RuntimeError("missed kill point")

    # A copied image has its own inode. Seed one fresh cache for that image.
    event += 1
    check("seed", event, save=True)
    saved = index.read_bytes()
    for i in range(3):
        if i:
            index.write_bytes(saved)
        delay = rng.uniform(0.01, 0.13)

        def consumed():
            if index.exists():
                return False
            time.sleep(delay)
            return True

        interrupt(start(f"load-{i}", event + 1024, save=True), consumed)
        check(f"after-load-{i}", event)
        print(f"walk after kill {delay:.3f}s after unlink", flush=True)

    for i, kind in enumerate(("short", "header", "payload")):
        data = bytearray(saved)
        if kind == "short":
            del data[-17:]
        else:
            data[16 if kind == "header" else len(data) // 2] ^= 1
        index.write_bytes(data)
        check(kind, event)
        print(f"walk after {kind} damage", flush=True)

    for i in range(3):
        if not i:
            index.write_bytes(saved)
        event += 1
        target = rng.randint(1 << 20, len(saved) // 2)
        interrupt(start(f"write-{i}", event, save=True),
                  lambda: temp.exists() and temp.stat().st_size >= target)
        size = temp.stat().st_size
        if size >= len(saved) or index.exists():
            raise RuntimeError("missed partial write")
        check(f"after-write-{i}", event)
        print(f"walk after kill at {size} bytes", flush=True)

    # A file from before the saves is stale even if its own bytes are intact.
    index.write_bytes(saved)
    check("stale", event + 197, jam=True)
    print("walk after stale index", flush=True)


if __name__ == "__main__":
    main(sys.argv[1], Path(sys.argv[2]), Path(sys.argv[3]), int(sys.argv[4]))
