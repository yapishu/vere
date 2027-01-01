"""Time a local Groups install or update on a disposable fake ship copy."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import time

START = """=/  m  (strand ,vase)
;<  =bowl  bind:m  get-bowl
"""
COMMIT = """=/  rev  ud:.^(cass:clay %cw /(scot %p our.bowl)/groups/(scot %da now.bowl))
;<  ~  bind:m  (send-raw-card [%pass /next %arvo %c %warp our.bowl %groups `[%sing %w [%ud +(rev)] /]])
;<  ~  bind:m  (poke [our.bowl %hood] kiln-commit+!>([%groups |]))
|-  ^-  form:m
;<  [=wire =sign-arvo]  bind:m  take-sign-arvo
?.  ?=([%clay %writ *] sign-arvo)  $
(pure:m !>(%desk-committed))"""
APPS = ".^((set [dude:gall ?]) %ge (scot %p our.bowl) %groups (scot %da now.bowl) /$)"
INIT = ".^(* %gx (scot %p our.bowl) %groups (scot %da now.bowl) /v4/init/noun)"
ZERO = "[0 %avow 0 %noun 0]"


def main(stage_history=None):
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("vere", type=Path)
    cli.add_argument("pier", type=Path, help="stopped fake zod")
    cli.add_argument("desk", type=Path, help="assembled desk-out")
    cli.add_argument("out", type=Path, help="new trial directory")
    cli.add_argument("cpu", type=int)
    cli.add_argument("mode", choices=["prepare", "stage", "install", "update"])
    cli.add_argument("--temporary-cache-size", type=int, help="override the worker's -C limit")
    args = cli.parse_args()
    vere = args.vere.resolve()
    agents = re.findall(r"%([a-z-]+)", (args.desk / "desk.bill").read_text())
    if len(set(agents)) != 24 or 'groups' not in agents:
        raise ValueError("unexpected desk.bill")
    args.out.mkdir()
    copy = args.out.resolve() / "zod"
    shutil.copytree(args.pier, copy)
    log = args.out / "ship.log"
    port = 48600 + 3 * args.cpu

    def click(code):
        hoon = (START + code).replace("\n", "  ").replace("'", "\\'")
        p = subprocess.run(["click", "-b", vere, "-kp", copy, hoon],
                           capture_output=True, text=True, timeout=1200)
        if p.returncode or not p.stdout.startswith("[0 %avow 0 %noun "):
            raise RuntimeError((p.stdout[:600], p.stderr[-600:]))
        return p.stdout.strip()

    def query(expression):
        return click(f"(pure:m !>({expression}))")

    def poke(agent, mark, payload):
        if click(f""";<  ~  bind:m  (poke [our.bowl %{agent}] %{mark} !>({payload}))
(pure:m !>(~))""") != ZERO:
            raise RuntimeError(mark)

    def prepare():
        pill = copy / ".urb/put/brass.pill"
        if pill.exists():
            raise FileExistsError(pill)
        poke("dojo", "lens-command",
             "[%$ [%dojo '+pill/brass %base %landscape, =cache |'] [%output-pill 'brass/pill']]")
        for _ in range(240):
            if pill.exists() and pill.stat().st_size and "brass: cache entries: 0" in log.read_text(errors="replace"):
                time.sleep(1)
                return
            time.sleep(1)
        raise TimeoutError("missing uncached pill")

    def measure():
        fresh = args.mode in ("install", "stage")
        if (query(APPS) == ZERO) != fresh:
            raise ValueError("unexpected initial Groups agents")
        if fresh:
            poke("dojo", "lens-command", "[%$ [%dojo '+hood/new-desk %groups'] [%app %hood]]")
        time.sleep(1)
        poke("hood", "kiln-mount", "[[(scot %p our.bowl) %groups (scot %da now.bowl) ~] %groups]")
        mount = copy / "groups"
        for _ in range(60):
            if (mount / "sys.kelvin").is_file():
                break
            time.sleep(.2)
        else:
            raise TimeoutError("mount")
        if mount.resolve() != mount:
            raise ValueError("unexpected mount")
        if args.mode == "stage" and stage_history:
            return stage_history(mount, click, query)
        subprocess.run(["rsync", "-a", "--delete", "--checksum",
                        str(args.desk.resolve()) + "/", mount], check=True)
        child, = Path(f"/proc/{proc.pid}/task/{proc.pid}/children").read_text().split()
        worker = Path("/proc") / child

        def cpu():
            fields = (worker / "stat").read_text().split()
            return (int(fields[13]) + int(fields[14])) / os.sysconf("SC_CLK_TCK")

        cpu_start = cpu()
        start = time.monotonic()
        if click(COMMIT) != "[0 %avow 0 %noun %desk-committed]":
            raise ValueError("commit")
        committed = time.monotonic()
        if args.mode == "stage":
            return dict(mode=args.mode, commit_s=committed-start)
        if fresh:
            poke("hood", "kiln-install", "[%groups our.bowl %groups]")
        # Channels starts Notes outside desk.bill. Gall retains stopped agents.
        want = set(agents) | {"notes"}
        for _ in range(40):
            report = query(APPS)
            live = set(re.findall(r"\[%([a-z-]+) 0\]", report))
            if live == want:
                break
            time.sleep(.5)
        else:
            raise ValueError(report)
        end = time.monotonic()
        cpu_s = cpu() - cpu_start
        peak = re.search(r"VmHWM:\s+(\d+)", (worker / "status").read_text())
        init = query(INIT)
        if init != "[0 %avow 0 %noun 0 0]":
            raise ValueError(init)
        return dict(mode=args.mode, cpu=args.cpu, agents=len(live), init=init,
                    commit_s=committed-start, activation_s=end-committed,
                    wall_s=end-start, worker_cpu_s=cpu_s, worker_peak_kib=int(peak[1]))

    with log.open("w") as out:
        cache = [] if args.temporary_cache_size is None else ["-C", str(args.temporary_cache_size)]
        proc = subprocess.Popen(["taskset", "-c", str(args.cpu), vere, *cache, "-t", "-L",
                                 "--no-dock", "-b", "127.0.0.1", "-p", str(port),
                                 "--http-port", str(port+1), "--https-port", str(port+2), copy],
                                stdout=out, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + 90
            while not (copy / ".urb/conn.sock").is_socket():
                if proc.poll() is not None or time.monotonic() > deadline:
                    raise RuntimeError("ship startup")
                time.sleep(.1)
            time.sleep(2)
            if args.mode == "prepare":
                prepare()
                return
            result = measure()
        finally:
            proc.terminate()
            proc.wait(timeout=120)
    print(json.dumps(result))


if __name__ == "__main__":
    main()
