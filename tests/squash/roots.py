#!/usr/bin/env python3
"""Time a synthetic squash loop through a live fake ship's eval thread."""
import argparse
import json
from pathlib import Path
import re
import subprocess

SOURCE = """=/  tree
  |=  [i=@ud n=@ud]
  ^-  stencil
  ?:  =(1 n)  [%full (sy ~[/leaf/{salt}/(scot %ud (mod i {kinds}))])]
  =/  half  (div n 2)
  [%half $(n half) $(i (add i half), n half)]
=/  sub  (tree 0 {leaves})
=/  leaf
  |=  i=@ud
  ^-  stencil
  [%full (sy ~[/root/(scot %ud i)])]
=/  n=@ud  {calls}
=/  sum=@ud  0
~>  %bout
|-
?:  =(0 n)  sum
=/  s  (squash:musk [%half sub (leaf n)])
$(n (dec n), sum (add sum (mug s)))
"""
CASES = [(1, 2048, 2048), (40, 2048, 2048), (40, 8192, 8192), (40, 8192, 4)]


def number(n):
    return f"{n:,}".replace(",", ".")


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("vere", type=Path)
    cli.add_argument("pier", type=Path)
    cli.add_argument("log", type=Path, help="running ship's combined output")
    args = cli.parse_args()
    result = []
    for salt in range(1, 4):
        for calls, leaves, kinds in CASES:
            source = SOURCE.format(salt=salt, calls=calls, leaves=number(leaves),
                                   kinds=number(kinds))
            offset = args.log.stat().st_size
            command = ["click", "-b", args.vere.resolve(), args.pier,
                       source.strip().replace("\n", "  ")]
            proc = subprocess.run(command, capture_output=True, text=True,
                                  check=True, timeout=120)
            reply = re.fullmatch(r"\[0 %avow 0 %noun (0x[0-9a-f]+|\d+)\]", proc.stdout.strip())
            lines = args.log.read_bytes()[offset:].decode(errors="replace")
            durations = re.findall(r"took (µs|ms|s)/([\d.]+)", lines)
            if not reply or len(durations) != 1:
                raise ValueError((proc.stdout, lines[-500:]))
            # The groups in "s/1.234.567" count microseconds.
            micros = int(durations[0][1].replace(".", ""))
            result.append(dict(salt=salt, calls=calls, leaves=leaves, kinds=kinds,
                               checksum=reply[1], microseconds=micros))
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
