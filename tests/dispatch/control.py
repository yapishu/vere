"""Time mint and a loop without tag switches on a fresh fake ship copy."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import time

LOOP = """=/  n=@ud  1.000.000
=/  sum=@  0
~>  %bout
|-
?:  =(n 0)  sum
$(n (dec n), sum (mix sum (mug n)))
"""


def compile_input(path, arm):
    # Change the literal to force 32 distinct mint inputs.
    atom = path.read_bytes()[::-1].hex().lstrip("0")
    value = ".".join(atom[max(0, i - 4):i] for i in reversed(range(len(atom), 0, -4)))
    return f"""=/  typ  p:!>(.)
=/  lib  (ream 0x{value})
=/  use  (ream '{arm}')
=/  i=@ud  32
=/  sum=@  0
~>  %bout
|-
?:  =(i 0)  sum
=/  gen=hoon  [%tsgr lib [use %sand %ud i]]
=/  res  (~(mule vi |) |.((~(mint ut typ) %noun gen)))
?>  ?=(%& -.res)
$(i (dec i), sum (add sum (mug p.res)))
"""


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("vere", type=Path)
    cli.add_argument("pier", type=Path)
    cli.add_argument("lib", type=Path)
    cli.add_argument("out", type=Path)
    cli.add_argument("cpu", type=int)
    a = cli.parse_args()
    a.out.mkdir()
    copy = a.out.resolve() / "zod"
    shutil.copytree(a.pier, copy)
    log = a.out / "ship.log"
    port = 48600 + 3*a.cpu
    cases = {"loop": LOOP, "csv": compile_input(a.lib / "csv.hoon", "parse"),
             "number-to-words": compile_input(a.lib / "number-to-words.hoon", "eng-us")}
    with log.open("w") as fp:
        p = subprocess.Popen(["taskset", "-c", str(a.cpu), a.vere.resolve(), "-t", "-L",
                              "--no-dock", "-b", "127.0.0.1", "-p", str(port),
                              "--http-port", str(port+1), "--https-port", str(port+2), copy],
                             stdout=fp, stderr=subprocess.STDOUT)
        try:
            deadline = time.monotonic() + 60
            while not (copy / ".urb/conn.sock").is_socket():
                if p.poll() is not None or time.monotonic() > deadline:
                    raise RuntimeError(log)
                time.sleep(.1)
            time.sleep(2)
            for key, code in cases.items():
                src = a.out / (key+".hoon")
                src.write_text(code)
                pos = log.stat().st_size
                result = subprocess.run(["click", "-b", a.vere.resolve(), "-i", src, copy],
                                        capture_output=True, text=True, check=True, timeout=180)
                lines = log.read_bytes()[pos:].decode(errors="replace")
                times = re.findall(r"took (?:µs|ms|s)/([\d.]+)", lines)
                if len(times) != 1 or not result.stdout.startswith("[0 %avow 0 %noun "):
                    raise ValueError((result.stdout[:120], lines[-400:]))
                print(json.dumps(dict(case=key, cpu=a.cpu, value=result.stdout.strip(),
                                      us=int(times[0].replace(".", "")))), flush=True)
        finally:
            p.terminate()
            p.wait(timeout=120)


if __name__ == "__main__":
    main()
