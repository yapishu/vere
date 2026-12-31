#!/usr/bin/env python3
"""Boot a new isolated fake ~zod and time its source upgrade on stock Vere."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tarfile
import time

from prepare import BASE, HERE, REV

ARM = "6b107363e18ea88f3fb049c2e17112001cf5ddbf4cf6d876f5f6fa9f26bf33d7"
SHARED = "fd49ff444ca436a31064436f2e20261cf284315ed66fca0edc0c93bad17d46c7"
RELEASE = "f8b08c53dd6d0aa9c4f7654f0a7bcd11e94089222888a3c99c0a10eedcbb377b"
BRASS = "b4babd14e9f1acbdb421b3c31c215ee637ad6691b7e382b99c6fd8991e623708"


def verify(path, digest):
    if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
        raise ValueError(f"unexpected contents of {path}")


def prepare(repo, root, mode, tests, release=None):
    pill = release.resolve() if release else repo / "bin/brass.pill"
    verify(pill, RELEASE if release else BRASS)
    root.mkdir(parents=True, exist_ok=False)
    paths = ["pkg/arvo", "pkg/base-dev", "pkg/landscape", "tests",
             "test-desk.bill", "nix/test-fake-ship.nix"]
    with (root / "source.tar").open("wb") as dest:
        subprocess.run(["git", "-C", repo, "archive", REV, *paths],
                       stdout=dest, check=True)
    with tarfile.open(root / "source.tar") as archive:
        archive.extractall(root, filter="data")
    arvo = root / "pkg/arvo"
    hoon = arvo / "sys/hoon.hoon"
    verify(hoon, BASE)
    if mode != "stock":
        patch, digest = {"shared": ("shared-probe.patch", SHARED),
                         "arm": ("squash-pure-arm.patch", ARM)}[mode]
        subprocess.run(["patch", "-s", "--fuzz=0", hoon, HERE / patch], check=True)
        verify(hoon, digest)
    if tests:
        shutil.copytree(root / "tests", arvo / "tests", symlinks=True)
        shutil.copyfile(root / "test-desk.bill", arvo / "desk.bill")
    for path in root.rglob("*"):
        if path.is_symlink() and not path.exists():
            raise ValueError(f"missing symlink target for {path}")
    return pill, arvo


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("vere", type=Path)
    cli.add_argument("urbit", type=Path)
    cli.add_argument("out", type=Path, help="new directory for this trial")
    cli.add_argument("--mode", choices=["stock", "shared", "arm"], default="stock")
    cli.add_argument("--tests", action="store_true")
    cli.add_argument("--release", type=Path, help="Vere 4.6 bootstrap pill")
    args = cli.parse_args()
    root = args.out.resolve()
    pill, arvo = prepare(args.urbit.resolve(), root, args.mode, args.tests, args.release)
    cmd = ["/usr/bin/time", "-o", root / "time", "-f", "%e %U %S %M",
           args.vere.resolve(), "-F", "zod", "-B", pill, "-l", "-x", "-t",
           "--no-dock", "-A", arvo, "-c", root / "pier"]
    marks = ["arvo: compiling hoon", "arvo: +load next", "clay: kernel updated",
             "clay: rebuilding %base", "gall: installing %acme"]
    times = {}
    start = time.monotonic()
    with (root / "boot.log").open("wb") as log, subprocess.Popen(
            cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT) as proc:
        for line in proc.stdout:
            log.write(line)
            for mark in marks:
                if mark.encode() in line and mark not in times:
                    times[mark] = round(time.monotonic() - start, 3)
                    print(times[mark], mark, flush=True)
        if proc.wait():
            raise RuntimeError(f"boot failed, see {root}/boot.log")
    (root / "stages.json").write_text(json.dumps(times, indent=2) + "\n")
    if len(times) != len(marks) or b"can't stat" in (root / "boot.log").read_bytes():
        raise ValueError("incomplete source upgrade")
    print("wall_s user_s system_s peak_KiB", (root / "time").read_text().strip())


if __name__ == "__main__":
    main()
