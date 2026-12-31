#!/usr/bin/env python3
"""Validate a disposable live fake ship through its local conn socket."""
import argparse
import hashlib
from pathlib import Path
import re
import subprocess
import tempfile
import textwrap
import time

from boot import ARM, BASE, SHARED
from prepare import literal

OK = "[0 %avow 0 %noun 0]"
SETS = """=/  a=stencil  [%full (sy ~[/one])]
=/  b=stencil  [%full (sy ~[/two])]
=((sy ~[/one /two]) (squash:musk [%half a b]))
"""
BLOCKED = """=/  resolve
  |=  x=@ud
  ^-  (unit *)
  ~&  %blocked-forced
  [~ x]
=/  a=stencil  [%full [~ ~ ~]]
=/  b=stencil  [%lazy 2 resolve]
=([~ ~ ~] (squash:musk [%half a b]))
"""
PROBE = """=/  resolve  |=(x=@ud ^-((unit *) !!))
=/  a=stencil  [%full ~]
=/  b=stencil  [%lazy 2 resolve]
?&  =([~ ~] (squash-pure:musk [%half a a]))
    =(~ (squash-pure:musk [%half a b]))
    =(~ (squash-pure:musk [%half b a]))
==
"""
MIXED = """=/  resolve
  |=  x=@ud
  ^-  (unit *)
  ~&  [%squash-forced x]
  [~ x]
=/  a=stencil  [%lazy 2 resolve]
=/  b=stencil  [%lazy 3 resolve]
=/  c=stencil  [%full (sy ~[/one /two])]
=/  d=stencil  [%half a [%half c c]]
=((sy ~[/one /two]) (squash:musk [%half d [%half d b]]))
"""
CRASH = """=/  resolve  |=(x=@ud ^-((unit *) !!))
=/  a=stencil  [%full [~ ~ ~]]
=/  b=stencil  [%lazy 2 resolve]
=/  res  (mule |.((squash:musk [%half a b])))
?=(%| -.res)
"""
LAZY = """=/  resolve
  |=  x=@ud
  ^-  (unit *)
  ~&  %lazy-forced
  [~ x]
=/  b=stencil  [%lazy 2 resolve]
=/  n=@  8
|-
?:  =(0 n)  =(~ (squash:musk b))
$(b [%half b b], n (dec n))
"""
BRASS = """=/  m  (strand ,vase)
;<  [=ship =desk =case]  bind:m  get-beak
;<  ~  bind:m  (poke [ship %dojo] %lens-command !>([%$ [%dojo '+pill/brass, =cache |'] [%output-pill 'brass/pill']]))
(pure:m !>(~))
"""


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("vere", type=Path)
    cli.add_argument("source", type=Path, help="source directory from boot.py")
    cli.add_argument("pier", type=Path, help="running disposable fake ship")
    cli.add_argument("log", type=Path, help="its combined stdout and stderr file")
    cli.add_argument("--tests", action="store_true", help="run upstream tests and maintenance")
    cli.add_argument("--brass", action="store_true", help="write an uncached brass pill")
    args = cli.parse_args()
    src = (args.source / "pkg/arvo/sys/hoon.hoon").read_bytes()
    sha = hashlib.sha256(src).hexdigest()
    if sha not in (BASE, SHARED, ARM):
        raise ValueError("unexpected Hoon source")
    arms = ["squash", "squash-pure"] if sha == ARM else ["squash"]
    start = args.log.stat().st_size

    def log():
        return args.log.read_bytes()[start:].decode(errors="replace")

    def click(code, *opts, expect=OK):
        cmd = ["click", "-b", str(args.vere.resolve()), *opts]
        with tempfile.NamedTemporaryFile(mode="w", suffix=".hoon") as tmp:
            tmp.write(code.strip() + "\n")
            tmp.flush()
            if "-c" in opts:
                cmd.extend([args.pier, code])
            else:
                cmd.extend(["-i", tmp.name, args.pier])
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=1200)
        if result.returncode or result.stdout.strip() != expect:
            raise RuntimeError((result.stdout[:500], result.stderr[-500:]))

    def identity():
        for name in arms:
            body = src.split(f"  ++  {name}\n".encode(), 1)[1].split(b"\n  --", 1)[0]
            body = body.split(b"\n  ::\n  ++  ", 1)[0]
            expr = f"=(-:{name}:musk -:q:(slap !>(musk) (ream {literal(body)})))"
            click(expr)
            print("live battery matches", name, flush=True)

    identity()
    if sha == ARM:
        click(PROBE)
    for code in [SETS, BLOCKED, MIXED, CRASH, LAZY]:
        click(code)
    if log().count("%blocked-forced") != 1:
        raise ValueError("blocked left child must still force the right")
    if re.findall(r"\[%squash-forced (\d+)\]", log()) != ["2", "2", "3"]:
        raise ValueError("unexpected resolver order")
    if log().count("%lazy-forced") != 256:
        raise ValueError("unexpected resolver count")
    print("mixed union, lazy effects and failure pass", flush=True)

    if args.tests:
        nix = (args.source / "nix/test-fake-ship.nix").read_text()
        poke = textwrap.dedent(nix.split("  poke = ''\n")[1].split("  '';")[0]).strip()
        groups = ["agents", "generators", "marks", "threads"]

        def send(name):
            if name in groups:
                call = f"[ship %test] %noun !>(%{name})"
            elif name == "pack":
                call = "[ship %hood] %helm-pack !>(~)"
            else:
                call = f"[ship %dojo] %lens-command !>([%$ [%dojo '+hood/{name}'] [%app %hood]])"
            click(poke + f"""
=/  m  (strand ,vase)
;<  [=ship =desk =case]  bind:m  get-beak
;<  ok=?  bind:m  (poke {call})
(pure:m !>(ok))
""", "-k", "-p")
        send("mass")
        click("[0 %fyrd [%base %test %noun %noun 0]]", "-c")
        for group in groups:
            send(group)
        for _ in range(240):
            if all(f"%all-{g}-built" in log() for g in groups):
                break
            time.sleep(1)
        else:
            raise TimeoutError("incomplete build checks")
        for name in ("mass", "pack", "trim", "mass", "meld", "mass"):
            send(name)
            time.sleep(2)
        identity()
        traces = log()
        if re.search("FAILED|CRASHED|Failed|failed|warn:", traces):
            raise ValueError("inspect test log")
        passed = re.findall(r"OK\s+(/tests/\S+)", traces)
        if len(passed) != 608:
            raise ValueError(f"unexpected test count {len(passed)}")
        print("unit tests passed", len(passed))
        builds = {k: len(re.findall(r"built\s+/" + k + "/", traces))
                  for k in ("app", "gen", "mar", "ted")}
        if builds != {"app": 23, "gen": 202, "mar": 91, "ted": 84}:
            raise ValueError(f"unexpected builds {builds}")
        print("builds", builds)
    if args.brass:
        pill = args.pier / ".urb/put/brass.pill"
        if pill.exists():
            raise FileExistsError(pill)
        click(BRASS, "-k", "-p")
        for _ in range(240):
            if pill.exists() and pill.stat().st_size and "brass: cache entries: 0" in log():
                break
            time.sleep(1)
        else:
            raise TimeoutError("uncached pill missing")
        print(pill)


if __name__ == "__main__":
    main()
