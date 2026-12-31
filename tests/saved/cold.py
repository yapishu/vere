"""Run one Linux cold start on a disposable offline checkpoint."""

import argparse
import ctypes as c
import os
from pathlib import Path
import subprocess


def drop(path):
    # Check the file cache through an untouched mapping.
    libc = c.CDLL(None, use_errno=True)
    libc.mmap.restype = c.c_void_p
    with path.open("rb") as f:
        size = c.c_size_t(path.stat().st_size)
        os.fsync(f.fileno())
        os.posix_fadvise(f.fileno(), 0, 0, os.POSIX_FADV_DONTNEED)
        addr = c.c_void_p(libc.mmap(None, size, 0, 2, f.fileno(), c.c_long(0)))
        if addr.value == c.c_void_p(-1).value:
            raise OSError(c.get_errno(), "mmap")
        try:
            vec = (c.c_ubyte * ((size.value + 4095) // 4096))()
            if libc.mincore(addr, size, vec):
                raise OSError(c.get_errno(), "mincore")
            if any(b & 1 for b in vec):
                raise RuntimeError(f"file still cached: {path.name}")
        finally:
            libc.munmap(addr, size)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    parser.add_argument("copy", type=Path)
    parser.add_argument("epoch", help="active epoch directory name")
    parser.add_argument("event", type=int, help="event already saved in the copy")
    parser.add_argument("mode", choices=["id", "stat", "full", "walk", "adaptive"])
    parser.add_argument("--high", type=int, default=512, help="memory.high in MiB")
    parser.add_argument("--cpu", type=int, default=2)
    parser.add_argument("--replay", type=int, default=0,
                        help="advance this disposable copy by N events and save")
    args = parser.parse_args()
    if args.replay < 0:
        parser.error("event count must be nonnegative")
    end = args.event + args.replay
    os.umask(0o077)
    if os.sysconf("SC_PAGESIZE") != 4096:
        parser.error("4 KiB pages required")
    urb = args.copy / ".urb"
    image = urb / "chk/image.bin"
    index = urb / "chk/sole.test"
    hit = args.mode in ("id", "stat", "full")
    if hit != index.exists():
        parser.error("provide a saved index for id/stat/full or remove it for walk/adaptive")
    drop(image)
    drop(urb / "log" / args.epoch / "data.mdb")
    if hit:
        drop(index)
    env = {k: v for k, v in os.environ.items() if not k.startswith("SOLE_")}
    env["SOLE_LOAD"] = args.mode if hit else "walk"
    if args.mode == "adaptive":
        env["SOLE_ADAPT"] = "1"
    if args.replay and hit:
        env["SOLE_SAVE"] = args.mode
    command = [
        "systemd-run", "--user", "--scope", "--collect", "--quiet",
        "-p", f"MemoryHigh={args.high}M", "-p", "MemorySwapMax=0",
        "/usr/bin/time", "-f", "wall=%e user=%U sys=%S inblock=%I major=%F minor=%R peak_kib=%M",
        "taskset", "-c", str(args.cpu), args.binary.resolve(), "play", "-y",
        "--loom", "32", "-n", str(end),
    ]
    if args.replay:
        command.extend(["-s", str(args.replay)])
    command.append(args.copy.resolve())
    run = subprocess.run(command, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    action = "hit" if hit else "walk"
    expected = f"SOLE {action} event={args.event} ".encode()
    for line in run.stdout.splitlines():
        if line.startswith((b"SOLE ", b"wall=")):
            print(line.decode())
    run.check_returncode()
    keep = hit if args.replay else args.mode == "id"
    if args.replay:
        done = f"play: events {args.event + 1}-{end} ".encode()
        if hit and f"SOLE wrote event={end} ".encode() not in run.stdout:
            raise RuntimeError("missing final index")
    else:
        done = f"already computed {end}".encode()
    if expected not in run.stdout or index.exists() != keep or done not in run.stdout:
        raise RuntimeError("unexpected boot path or event number")


if __name__ == "__main__":
    main()
