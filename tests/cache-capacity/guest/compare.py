"""One-vCPU Linux guests with private disk and swap overlays, no NIC."""

import json
import os
import re
import subprocess
import tempfile
import time
from pathlib import Path

if not __debug__:
    raise RuntimeError("run with Python assertions enabled")
os.umask(0o077)
D = Path(os.environ["CAPACITY_LAB"]).resolve()
V = D / "vm"
J = D / "guests"
J.mkdir(exist_ok=True)
K = V / "vmlinuz"


def overlay(base, tmp):
    out = tmp / (base.name + ".qcow2")
    assert not base.stat().st_mode & 0o222
    subprocess.run(
        ["qemu-img", "create", "-q", "-f", "qcow2", "-F", "raw", "-b", base, out],
        check=True,
    )
    return out


def run(
    tag,
    mode,
    build,
    size,
    core,
    mem=2048,
    loom=31,
    iteration=0,
    physical=False,
    with_swap=True,
    allow_loom=False,
    output_dir=J,
):
    assert (
        mode in ("install", "update")
        and build in ("stock", "warm", "packed", "default")
        and size in (0, 50000, 100000, 200000)
    )
    assert mem in (2048, 1536, 1024, 4096) and loom in (31, 33)
    storage = D / "io" if physical else V
    required = [K, V / "root.ext4", storage / (mode + ".ext4")]
    if with_swap:
        required.append(storage / "swap.raw")
    for image in required:
        if not image.is_file():
            raise FileNotFoundError(image)
    if allow_loom and with_swap:
        raise ValueError("the mapping test uses a swapless guest")
    boot_arg = " allow-loom" if allow_loom else ""
    folder = output_dir / tag
    assert re.fullmatch(r"[a-z0-9-]+", tag) and not folder.exists()
    folder.mkdir()
    start = time.monotonic()
    print("begin", tag, core, flush=True)
    if "," in str(D):
        raise ValueError("commas in QEMU drive paths")
    rdrive = V / "root.ext4"
    extra = ",cache=none" if physical else ""
    with tempfile.TemporaryDirectory(dir=storage) as tmp:
        disk = overlay(storage / (mode + ".ext4"), Path(tmp))
        opts = [
            "taskset",
            "-c",
            str(core),
            "qemu-system-x86_64",
            "-nodefaults",
            "-no-user-config",
            "-display",
            "none",
            "-no-reboot",
            "-nic",
            "none",
            "-serial",
            "stdio",
            "-monitor",
            "none",
            "-machine",
            "pc,accel=kvm",
            "-cpu",
            "host",
            "-smp",
            "1",
            "-m",
            str(mem),
            "-kernel",
            K,
            "-append",
            f"console=ttyS0 quiet panic=1 root=/dev/vda rootfstype=ext4 rootflags=noload ro init=/init -- {mode} {build} {size} {loom}{boot_arg}",
            "-drive",
            f"file={rdrive},format=raw,if=virtio,readonly=on",
            "-drive",
            f"file={disk},format=qcow2,if=virtio{extra}",
        ]
        if with_swap:
            swap = overlay(storage / "swap.raw", Path(tmp))
            opts.extend(["-drive", f"file={swap},format=qcow2,if=virtio{extra}"])
        log = folder / "serial"
        with log.open("wb") as fp:
            code = subprocess.run(
                opts, stdin=subprocess.DEVNULL, stdout=fp, stderr=fp, timeout=1600
            ).returncode
    data = log.read_text(errors="replace").splitlines()
    r = {
        "name": tag,
        "mode": mode,
        "build": build,
        "size": size,
        "cpu": core,
        "mem": mem,
        "loom": loom,
        "round": iteration,
        "physical": physical,
        "code": code,
        "elapsed": time.monotonic() - start,
    }
    marks = {}
    for line in data:
        if line.startswith("GUEST_") and " " in line:
            name, value = line.split(" ", 1)
            if name == "GUEST_MARK":
                k, metrics = json.loads(value)
                marks[k] = metrics
            if name in ["GUEST_START", "GUEST_END", "GUEST_JOB", "GUEST_PEAK"]:
                r[name[6:].lower()] = json.loads(value)
    r["marks"] = marks
    r["ok"] = (
        not code
        and r.get("job", {}).get("ok", False)
        and "GUEST_STOP" in data
        and "GUEST_COMPLETE" in data
        and "UNMOUNT_FAILED" not in data
    )
    if r["ok"]:
        m = r["job"]["marks"]
        r["wall"] = m["verify"]["t"] - m["commit"]["t"]
        r["cpu_s"] = sum(
            m["verify"]["worker"][f] - m["commit"]["worker"][f] for f in ("user", "sys")
        )
        assert (
            r["job"]["before"] == (0 if mode == "install" else 24)
            and r["job"]["after"] == 25
        )
        assert (
            r["job"]["init_ok"]
            and r["job"]["revision_ok"]
            and r["job"]["persistent"] == 50000
        )
        assert r["job"]["temporary"] == (
            size or (200000 if build == "default" else 50000)
        )
        assert r["end"]["oom_kill"] == 0 and r["job"]["loom"] == loom
        assert mem - 300 < r["start"]["MemTotal"] / 1024 < mem
        if with_swap:
            assert r["start"]["SwapTotal"] > 1_900_000
        else:
            assert r["job"]["overcommit"] == int(allow_loom)
            assert r["start"]["SwapTotal"] == r["end"]["SwapTotal"] == 0
            assert r["end"]["pswpin"] == r["end"]["pswpout"] == 0
        print(
            "end",
            tag,
            seconds(r["wall"]),
            seconds(r["cpu_s"]),
            "avail",
            r["peak"]["all"]["MemAvailable"] // 1024,
            "swap",
            r["end"]["pswpout"],
            flush=True,
        )
    else:
        print("failed", tag, code, list(marks)[-1:] or "boot", flush=True)
    (folder / "stats.json").write_text(json.dumps(r, indent=2))
    return r


def seconds(x):
    return f"{x:.2f}"
