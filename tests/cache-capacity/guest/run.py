"""Measure the mounted Groups desk inside the networkless guest."""

import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

import groups

p = Path("/work/ship")
target = Path("/desks/groups")
mode, lim = sys.argv[1:3]
loom = sys.argv[3]
assert loom in ("31", "33")
assert mode in ("install", "update")
if not (
    Path("/sys/block/vdb").exists()
    and Path("/dev/vdb").is_block_device()
    and "init=/init" in Path("/proc/cmdline").read_text()
    and os.path.ismount("/work/ship")
):
    raise RuntimeError("expected a disposable test guest")
assert Path.cwd() == Path("/work") and (p / ".urb/chk/image.bin").is_file()
assert [
    i.partition(":")[0].strip()
    for i in Path("/proc/net/dev").read_text().splitlines()[2:]
] == ["lo"]
assert (p / "groups").resolve() == p / "groups"
clock = time.monotonic
t0 = clock()
proc = None
worker = None
stats = dict(
    mode=mode,
    limit=int(lim),
    loom=int(loom),
    overcommit=int(Path("/proc/sys/vm/overcommit_memory").read_text()),
)
wp = Path("result.json")


def emit():
    tmp = wp.with_suffix(".tmp")
    tmp.write_text(json.dumps(stats))
    tmp.replace(wp)


def metrics():
    if worker is None:
        return {}
    try:
        text = (worker / "stat").read_text().rsplit(")", 1)[1].split()
        vals = (worker / "status").read_text()
        io = dict(line.split(": ") for line in (worker / "io").read_text().splitlines())
        return dict(
            user=int(text[11]) / os.sysconf("SC_CLK_TCK"),
            sys=int(text[12]) / os.sysconf("SC_CLK_TCK"),
            minor=int(text[7]),
            major=int(text[9]),
            rss=int(text[21]) * os.sysconf("SC_PAGE_SIZE"),
            peak=1024 * int(re.search(r"VmHWM:\s+(\d+)", vals)[1]),
            read=int(io["read_bytes"]),
            write=int(io["write_bytes"]),
        )
    except (OSError, ValueError, TypeError):
        return {}


def phase(key):
    stats.setdefault("marks", {})[key] = dict(t=clock() - t0, worker=metrics())
    stats["phase"] = key
    emit()
    print(key, round(clock() - t0, 2), flush=True)


def send(command):
    s = (groups.START + command).replace("\n", "  ").replace("'", "\\'")
    r = subprocess.run(
        ["click", "-b", "/vere", "-kp", p, s], capture_output=True, timeout=1500
    )
    if r.returncode or not r.stdout.startswith(b"[0 %avow 0 %noun "):
        raise RuntimeError("query failed")
    return r.stdout.strip().decode(errors="replace")


def query(expr):
    return send(f"(pure:m !>({expr}))")


def poke(mark, body):
    if (
        send(
            f";<  ~  bind:m  (poke [our.bowl %hood] %{mark} !>({body}))  (pure:m !>(~))"
        )
        != groups.ZERO
    ):
        raise RuntimeError("poke failed")


def agents():
    return set(re.findall(r"\[%([a-z0-9-]+) 0\]", query(groups.APPS)))


def rev():
    s = query("ud:.^(cass:clay %cw /(scot %p our.bowl)/groups/(scot %da now.bowl))")
    return int(re.fullmatch(r"\[0 %avow 0 %noun ([0-9.]+)\]", s)[1].replace(".", ""))


def trial():
    global proc, worker
    wset = set(re.findall(r"%([a-z0-9-]+)", (target / "desk.bill").read_text())) | {
        "notes"
    }
    assert len(wset) == 25
    flags = ["-C", lim] if int(lim) else []
    cmd = [
        "/vere",
        "--loom",
        loom,
        "--sand-zone",
        "4",
        *flags,
        "-t",
        "-L",
        "--no-dock",
        "-b",
        "127.0.0.1",
        "-p",
        "39871",
        "--http-port",
        "39872",
        "--https-port",
        "39873",
        p,
    ]
    phase("boot")
    proc = subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT)
    deadline = clock() + 900
    while not (p / ".urb/conn.sock").is_socket():
        if proc.poll() is not None:
            marker = f"boot: mapping {2 ** (int(loom) - 20)}MB failed"
            stats["mapping_failed"] = marker in Path("ship.log").read_text(
                errors="replace"
            )
            raise RuntimeError("startup failed")
        if clock() > deadline:
            raise TimeoutError("startup timeout")
        time.sleep(0.1)
    time.sleep(2)
    (child,) = Path(f"/proc/{proc.pid}/task/{proc.pid}/children").read_text().split()
    worker = Path("/proc") / child
    args = (worker / "cmdline").read_bytes().split(b"\0")
    stats["temporary"] = int(args[args.index(b"--temporary-cache-size") + 1])
    stats["persistent"] = int(args[args.index(b"--persistent-cache-size") + 1])
    assert (not int(lim) or stats["temporary"] == int(lim)) and stats[
        "persistent"
    ] == 50000
    phase("inspect")
    before = agents()
    stats["before"] = len(before)
    if bool(before) != (mode == "update") or (mode == "update" and len(before) != 24):
        raise RuntimeError("initial agents")
    orig = rev()
    phase("mount")
    m = p / "groups"
    if not (m / "sys.kelvin").exists():
        poke(
            "kiln-mount", "[[(scot %p our.bowl) %groups (scot %da now.bowl) ~] %groups]"
        )
        for _ in range(200):
            if (m / "sys.kelvin").is_file():
                break
            time.sleep(0.2)
        else:
            raise TimeoutError("mount")
    if "version+[12 2 0]" not in (m / "desk.docket-0").read_text():
        raise RuntimeError("unexpected source")
    subprocess.run(
        ["rsync", "-a", "--delete", "--checksum", str(target) + "/", m], check=True
    )
    phase("commit")
    if send(groups.COMMIT) != "[0 %avow 0 %noun %desk-committed]":
        raise RuntimeError("commit")
    phase("activate")
    if mode == "install":
        poke("kiln-install", "[%groups our.bowl %groups]")
    for _ in range(40):
        live = agents()
        stats["after"] = len(live)
        if live == wset:
            break
        time.sleep(0.5)
    else:
        raise RuntimeError("agents did not start")
    phase("verify")
    stats["revision_ok"] = rev() == orig + 1
    init = query(groups.INIT.replace(".^(* ", ".^([* *] "))
    stats["init_ok"] = init.startswith("[0 %avow 0 %noun ") and init.endswith("]")
    import hashlib

    stats["init_digest"] = hashlib.sha256(init.encode()).hexdigest()
    if not (stats["init_ok"] and stats["revision_ok"]):
        raise RuntimeError("validation")
    phase("verified")
    stats["valid"] = True


with open("ship.log", "w") as log:
    try:
        trial()
    except Exception as e:
        stats["failure"] = stats["phase"]
        stats["exception"] = type(e).__name__
        print("failure", stats["failure"], type(e).__name__, flush=True)
        if isinstance(e, RuntimeError):
            print(e, flush=True)
    finally:
        phase("shutdown")
        if proc:
            if proc.poll() is None:
                proc.terminate()
            try:
                stats["exit"] = proc.wait(timeout=200)
            except subprocess.TimeoutExpired:
                proc.kill()
                stats["exit"] = proc.wait()
        stats["ok"] = bool(stats.get("valid")) and stats.get("exit") == 0
        phase("end")
sys.exit(0 if stats["ok"] else 1)
