"""Kill disposable offline replays at index and checkpoint boundaries."""

import argparse
import os
from pathlib import Path
import shutil
import signal
import subprocess
import time


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path, help="build with interrupt.patch")
    parser.add_argument("source", type=Path, help="stopped copy with an ID index")
    parser.add_argument("output", type=Path, help="fresh directory for test copies")
    parser.add_argument("event", type=int, help="checkpoint event")
    args = parser.parse_args()
    os.umask(0o077)
    args.output.mkdir()
    for stage, expected, advance in [
        ("loading", "walk", 0),
        ("loaded", "hit", 0),
        ("partial", "hit", 0),
        ("durable", "walk", 1),
    ]:
        pier = args.output / stage
        shutil.copytree(args.source, pier)
        chk = pier / ".urb/chk"
        log = args.output / (stage + ".log")
        env = {k: v for k, v in os.environ.items() if not k.startswith("SOLE_")}
        env["SOLE_LOAD"] = "id"
        cmd = [args.binary.resolve(), "play", "-y", "--loom", "32", "-n"]
        end = args.event + (1024 if stage == "loaded" else 1)
        with log.open("xb") as out, subprocess.Popen(
            [*cmd, str(end), pier], stdout=out, stderr=subprocess.STDOUT,
            env={**env, "SOLE_KILL_" + stage.upper(): "1"},
        ) as proc:
            deadline = time.monotonic() + 120
            try:
                while proc.poll() is None:
                    if time.monotonic() > deadline:
                        raise TimeoutError(stage)
                    if ((stage == "loading" and (chk / "sole.try").exists()) or
                            (stage == "loaded" and b"SOLE hit " in log.read_bytes())):
                        proc.kill()
                        break
                    time.sleep(0.002)
            finally:
                if proc.poll() is None:
                    proc.kill()
                proc.wait()
        if proc.returncode != -signal.SIGKILL:
            raise RuntimeError(f"{stage}: missed kill point")
        if stage != "loading" and b"SOLE hit " not in log.read_bytes():
            raise RuntimeError(f"{stage}: initial load missed")
        event = args.event + advance
        run = subprocess.run([*cmd, str(event), pier], env=env, stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT)
        (args.output / (stage + "-boot.log")).write_bytes(run.stdout)
        run.check_returncode()
        if (f"SOLE {expected} event={event} ".encode() not in run.stdout or
                f"already computed {event}".encode() not in run.stdout or
                (chk / "sole.test").exists() != (expected == "hit") or
                (chk / "sole.try").exists()):
            raise RuntimeError(f"{stage}: unexpected recovery")
        print(stage, event, expected, flush=True)


if __name__ == "__main__":
    main()
