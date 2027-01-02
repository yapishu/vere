"""Check which memo limits reach the worker of a disposable fake ship."""

from pathlib import Path
import json
import subprocess
import sys
import time
import tempfile
import shutil

assert Path.cwd() == Path("/work") and [
    i.partition(":")[0].strip()
    for i in Path("/proc/net/dev").read_text().splitlines()[2:]
] == ["lo"]
source = Path("/work/seed")

default = int(sys.argv[1])
for flags, expected in [
    ([], default),
    (["-C", "50000"], 50000),
    (["--memo-cache-limit", "100000"], 100000),
    (["-C", "0"], 0),
    (["-M", "40000"], default),
]:
    with tempfile.TemporaryDirectory(dir="/work") as scratch:
        ship = Path(scratch) / "fake"
        shutil.copytree(source, ship)
        with open("worker.log", "wb") as f:
            p = subprocess.Popen(
                ["/vere", "-t", "--no-dock", "-L", "-b", "127.0.0.1", *flags, ship],
                stdout=f,
                stderr=subprocess.STDOUT,
            )
            try:
                for _ in range(450):
                    assert p.poll() is None
                    if (ship / ".urb/conn.sock").is_socket():
                        break
                    time.sleep(0.1)
                else:
                    raise RuntimeError("startup")
                respond = subprocess.check_output(
                    [
                        "click",
                        "-b",
                        "/vere",
                        "-kp",
                        ship,
                        "=/  m  (strand ,vase)  ;<  =bowl  bind:m  get-bowl  (pure:m !>(~))",
                    ],
                    timeout=120,
                )
                assert respond.strip() == b"[0 %avow 0 %noun 0]"
                children = (
                    Path(f"/proc/{p.pid}/task/{p.pid}/children").read_text().split()
                )
                (child,) = children
                args = Path(f"/proc/{child}/cmdline").read_bytes().split(b"\0")

                def option(x):
                    return int(args[args.index(x.encode()) + 1])

                temporary = option("--temporary-cache-size")
                persistent = option("--persistent-cache-size")
                assert temporary == expected and persistent == (
                    40000 if "-M" in flags else 50000
                )
                print(
                    json.dumps(
                        dict(flags=flags, temporary=temporary, persistent=persistent)
                    ),
                    flush=True,
                )
            finally:
                if p.poll() is None:
                    p.terminate()
                assert p.wait(timeout=40) == 0
