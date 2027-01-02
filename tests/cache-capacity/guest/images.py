"""Build private guest images from two stopped, offline test fixtures."""

import argparse
import os
import re
import shutil
import subprocess
import sys
import sysconfig
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
LAB = Path(os.environ["CAPACITY_LAB"]).resolve()
V = LAB / "vm"


def file(src, dest):
    dest.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(src, dest)
    dest.chmod(0o755 if os.access(src, os.X_OK) else 0o644)


def base_image(path, source=None, mib=7168):
    with path.open("xb") as f:
        f.truncate(mib * 2**20)
    if source is None:
        subprocess.run(["mkswap", "-f", path], check=True)
    else:
        subprocess.run(
            [
                "mke2fs",
                "-t",
                "ext4",
                "-m",
                "0",
                "-q",
                "-d",
                source,
                "-L",
                path.stem,
                "-E",
                "lazy_itable_init=0,lazy_journal_init=0",
                path,
            ],
            check=True,
        )
        subprocess.run(["e2fsck", "-fn", path], check=True)
    path.chmod(0o400)


def guest_root(root):
    for sub in [
        "dev",
        "etc",
        "proc",
        "sys",
        "tmp",
        "work",
        "run",
        "usr/local/bin",
        "usr/lib",
        "usr/bin",
        "bin",
        "scripts",
        "desks",
        "lib64",
    ]:
        (root / sub).mkdir(parents=True, exist_ok=True)
    (root / "lib").symlink_to("usr/lib")
    (root / "vere").symlink_to("/run/vere")
    file("/usr/bin/busybox", root / "bin/busybox")
    for applet in "sh cat sed mv ls sleep dirname basename rm env grep mkdir tr cut wc printf awk sort".split():
        (root / "bin" / applet).symlink_to("busybox")
    for name in ["click", "click-format"]:
        file(shutil.which(name), root / "usr/local/bin" / name)
    bins = {
        Path(sys.executable).resolve(): "usr/bin/python3",
        "/usr/bin/rsync": "usr/bin/rsync",
        "/usr/bin/nc.openbsd": "usr/bin/nc",
        "/usr/bin/mktemp": "usr/bin/mktemp",
        "/bin/bash": "bin/bash",
    }
    for src, dest in bins.items():
        file(src, root / dest)
    std = Path(sysconfig.get_path("stdlib"))
    shutil.copytree(
        std,
        root / "usr/lib" / std.name,
        ignore=shutil.ignore_patterns(
            "__pycache__",
            "*.pyc",
            "test",
            "tests",
            "idlelib",
            "tkinter",
            "site-packages",
        ),
    )
    libs = set()
    for binary in [*bins, *std.glob("lib-dynload/*.so")]:
        raw = subprocess.run(
            ["ldd", binary], capture_output=True, text=True, check=True
        ).stdout
        libs.update(re.findall(r"(/[A-Za-z0-9._/+-]+)\s+\(0x", raw))
    for lib in libs:
        file(lib, root / lib.lstrip("/"))
    for build in ["stock", "warm", "packed", "default"]:
        file(LAB / build, root / "bin" / build)
    file(LAB / "work/tests/squash/groups.py", root / "scripts/groups.py")
    for name in ["monitor.py", "run.py"]:
        file(HERE / name, root / "scripts" / name)
    file(HERE / "init", root / "init")
    (root / "init").chmod(0o755)
    (root / "etc/passwd").write_text("root:x:0:0::/tmp:/bin/sh\n")
    (root / "etc/group").write_text("root:x:0:\n")
    (root / "etc/hosts").write_text("127.0.0.1 localhost\n")
    shutil.copytree(LAB / "work/bundle/groups", root / "desks/groups")


def main():
    os.umask(0o077)
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument(
        "kernel", type=Path, help="Linux kernel with virtio-blk and ext4 built in"
    )
    cli.add_argument(
        "update",
        type=Path,
        help="stopped disposable pier with Groups 12.2.0 mounted and live",
    )
    cli.add_argument(
        "install",
        type=Path,
        help="stopped disposable pier with Groups 12.2.0 uninstalled and unmounted",
    )
    args = cli.parse_args()
    if not __debug__:
        cli.error("run with assertions enabled")
    for seed in [args.update, args.install]:
        if (
            not (seed / ".urb/chk/image.bin").is_file()
            or (seed / ".vere.lock").exists()
            or (seed / ".urb/conn.sock").exists()
        ):
            cli.error("use two stopped offline test copies with checkpoints")
        if seed.resolve() in [LAB, *LAB.parents]:
            cli.error("choose a separate scratch directory")
    V.mkdir()
    file(args.kernel, V / "vmlinuz")
    with tempfile.TemporaryDirectory(dir=V) as tmp:
        guest_root(Path(tmp))
        base_image(V / "root.ext4", tmp, 768)
    for case in ["update", "install"]:
        base_image(V / (case + ".ext4"), getattr(args, case))
    base_image(V / "swap.raw", mib=2048)


if __name__ == "__main__":
    main()
