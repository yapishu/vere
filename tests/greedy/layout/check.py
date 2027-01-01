"""Compare the linked x86-64 interpreter across the four padding sizes."""

from pathlib import Path
import subprocess
import re
import json
import hashlib
import sys
import struct


def verify(root, variant, pad):
    binary = root / f"{variant}-{pad}"
    dump = subprocess.check_output(
        ["objdump", "-d", "--disassemble=_n_burn", "--no-show-raw-insn", binary],
        text=True,
    )
    rows = [
        (int(a, 16), b) for a, b in re.findall(r"^\s*([0-9a-f]+):\s+(.+)$", dump, re.M)
    ]
    table = subprocess.check_output(["nm", "-S", binary], text=True)
    addr, size = map(
        lambda s: int(s, 16),
        re.search(r"^(\w+) (\w+) t _n_burn$", table, re.M).groups(),
    )
    assert rows[0][0] == addr
    if pad == "plain":
        return {"address": hex(addr), "bytes": size}
    matches = [
        i
        for i, (a, b) in enumerate(rows)
        if b.startswith("jmp ")
        and b.split()[1] == f"{a + 2 + pad:x}"
        and [s for _, s in rows[i + 1 : i + 1 + pad]] == ["nop"] * pad
    ]
    (i,) = matches
    start = rows[i][0] + 2
    assert rows[i + 1 + pad][0] == start + pad
    del rows[i + 1 : i + 1 + pad]

    def offset(a):
        assert not start <= a < start + pad
        return a - addr - (pad if a >= start else 0)

    # Check all indirect opcode destinations, including the halt label.
    base, nbytes = (
        int(s, 16)
        for s in re.search(r"^(\w+) (\w+) r _n_burn\.lab$", table, re.M).groups()
    )
    raw = subprocess.check_output(
        [
            "objdump",
            "-s",
            "-j",
            ".rodata",
            f"--start-address={base}",
            f"--stop-address={base + nbytes}",
            binary,
        ],
        text=True,
    )
    contents = bytes.fromhex(
        "".join(
            "".join(line[1:5])
            for line in map(str.split, raw.splitlines())
            if line and re.fullmatch("[0-9a-f]+", line[0])
        )
    )
    assert len(contents) == nbytes
    destinations = [pc for (pc,) in struct.iter_unpack("<Q", contents)]
    assert set(destinations) - {0} <= {a for a, b in rows}
    assert destinations[0] == start - 2
    code = [str([offset(pc) if pc else None for pc in destinations])]
    # Full LTO uses absolute addresses for these two data symbols.
    # Keep every other immediate literal, even if it looks like a pointer.
    data = {
        int(address, 16): name
        for address, name in re.findall(
            r"^(\w+) \w+ [dD] (u3j_Dash|__stderr_FILE)$", table, re.M
        )
    }

    def immediate(match):
        name = data.get(int(match[1], 16))
        return f"$<{name}>" if name else match[0]

    for a, b in rows:
        b = re.sub(r"\$0x([0-9a-f]+)\b", immediate, b)
        b = re.sub(
            r"([0-9a-f]+) <_n_burn\+0x\w+>",
            lambda m: f"loop+{offset(int(m[1], 16))}",
            b,
        )
        b = re.sub(r"[0-9a-f]+ <([^>]+)>", r"<\1>", b)
        b = re.sub(r"-?0x[0-9a-f]+\(%rip\)", "(%rip)", b)
        code.append(f"{offset(a)} {b}")
    return {
        "address": hex(addr),
        "bytes": size,
        "padding_offset": start - addr,
        "instructions": len(rows),
        "opcodes": len(destinations),
        "normalized_sha256": hashlib.sha256("\n".join(code).encode()).hexdigest(),
    }


if __name__ == "__main__":
    root = Path(sys.argv[1]).resolve()
    results = {}
    for v in sys.argv[2:] or ("warm", "packed", "out"):
        r = results[v] = {p: verify(root, v, p) for p in [0, 16, 32, 48, "plain"]}
        assert all(
            r[p]["address"] == r[0]["address"]
            and r[p]["bytes"] == r[0]["bytes"] + p
            and r[p]["normalized_sha256"] == r[0]["normalized_sha256"]
            for p in (16, 32, 48)
        )
    print(json.dumps(results, indent=2))
