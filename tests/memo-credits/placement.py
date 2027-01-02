"""Verify hot code addresses, then run every layout on every physical core."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
import json
from pathlib import Path
import re
import subprocess
import sys


def inspect(binary):
    names = subprocess.check_output(["nm", "-S", binary], text=True)
    symbols = {
        name: [int(addr, 16), int(size, 16)]
        for addr, size, name in re.findall(r"^(\w+) (\w+) \w (\w+)$", names, re.M)
    }
    hot = [
        "_n_burn",
        "u3a_gain",
        "u3a_lose",
        "u3a_walloc",
        "u3r_mug",
        "u3h_git",
        "u3h_put_get_with",
        "u3z_toss",
        "u3z_find",
    ]
    lines = subprocess.check_output(
        ["objdump", "-d", "--no-show-raw-insn", "--disassemble=_n_burn", binary],
        text=True,
    )
    # Keep instruction offsets and all immediates except the two global addresses.
    body = re.findall(r"^\s*([0-9a-f]+):\s+(.+)$", lines, re.M)
    assert int(body[0][0], 16) == symbols["_n_burn"][0]
    code = []
    for a, inst in body:
        for var in ("__stderr_FILE", "u3j_Dash"):
            inst = inst.replace(f"$0x{symbols[var][0]:x},", f"$<{var}>,")
        inst = re.sub(r"[0-9a-f]+ <([^>]+)>", r"<\1>", inst)
        inst = re.sub(r"-?0x[0-9a-f]+\(%rip\)", "(%rip)", inst)
        code.append(f"{int(a, 16) - int(body[0][0], 16)} {inst}")
    return dict(
        symbols={n: symbols[n] for n in hot},
        instructions=len(code),
        normalized_sha256=sha256("\n".join(code).encode()).hexdigest(),
    )


def verify(directory):
    out = {}
    for policy in ("base", "test"):
        for pad in (0, 16, 32, 48, 64):
            key = f"{policy}-{pad}"
            row = out[key] = inspect(directory / key)
            original = out["base-0"]
            delta = row["symbols"]["_n_burn"][0] - original["symbols"]["_n_burn"][0]
            assert (
                row["symbols"]["_n_burn"][0]
                == out[f"base-{pad}"]["symbols"]["_n_burn"][0]
            )
            assert row["normalized_sha256"] == original["normalized_sha256"]
            for name, (address, size) in row["symbols"].items():
                control, length = original["symbols"][name]
                if name != "u3z_find":
                    assert address == control + delta, (key, name, address, control)
                if name != "u3z_toss":
                    assert size == length
    # The inline assembly can change code generation in the GC function.
    # Measure the actual displacement instead of assuming it equals the fill.
    starts = [out[f"base-{pad}"]["symbols"]["_n_burn"][0] for pad in (16, 32, 48, 64)]
    assert starts == [starts[0] + i * 16 for i in range(4)]
    return out


def assignments(cores, turn):
    jobs = []
    for i in range(4):
        for side, policy in enumerate(("base", "test")):
            slot = 2 * ((i + turn // 2) % 4) + (side ^ (turn % 2))
            jobs.append((turn, policy, (i + 1) * 16, cores[slot]))
    assert len({j[3] for j in jobs}) == 8
    return jobs


def run(job):
    turn, policy, offset, cpu = job
    binary = args.directory / f"{policy}-{offset}"
    row = json.loads(
        subprocess.check_output(
            [
                sys.executable,
                "-B",
                args.driver,
                binary,
                args.seed,
                str(cpu),
                str(args.first),
                str(args.last),
            ]
        )
    )
    assert row["events"] == args.last - args.first + 1 and row["cpu"] == cpu
    return dict(trial=turn + 1, build=policy, offset=offset, **row)


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("directory", type=Path)
    p.add_argument("driver", type=Path)
    p.add_argument("seed", type=Path)
    p.add_argument("--first", type=int, default=95002)
    p.add_argument("--last", type=int, default=111385)
    p.add_argument("--cores", type=int, nargs=8, default=list(range(0, 16, 2)))
    args = p.parse_args()
    with (args.directory / "symbols.json").open("x") as out:
        print(json.dumps(verify(args.directory), indent=2), file=out)
    with (
        ThreadPoolExecutor(8) as pool,
        (args.directory / "times.jsonl").open("x") as log,
    ):
        for turn in range(8):
            rows = list(pool.map(run, assignments(args.cores, turn)))
            for row in rows:
                print(json.dumps(row), file=log, flush=True)
            print(turn + 1, *(round(row["wall_s"], 2) for row in rows), flush=True)
