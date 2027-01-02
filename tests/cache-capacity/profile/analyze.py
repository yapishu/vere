"""Summarize time in the worker between commit and the successful Gall check."""

import json
import re
import struct
import subprocess
from collections import Counter

from measure import P, read

jets = [
    "bran",
    "crop",
    "fish",
    "fuse",
    "mint",
    "mull",
    "nest1",
    "nest2",
    "redo",
    "rest",
]


def counts(counter, n=15):
    return dict(counter.most_common(n))


def span(binary, func):
    raw = subprocess.check_output(["nm", "-S", "--defined-only", binary], text=True)
    pairs = [
        (int(s, 16), int(k, 16))
        for s, k, t, sym, *_ in [
            line.split() for line in raw.splitlines() if len(line.split()) >= 4
        ]
        if sym == func
    ]
    ((start, n),) = pairs
    return (start, start + n)


def decode(binary, addresses):
    addresses = sorted(set(addresses))
    inp = "\n".join(map(hex, addresses)) + "\n"
    out = subprocess.check_output(
        ["addr2line", "-e", binary, "-aif"], text=True, input=inp
    )
    symbols = {}
    rows = re.split(r"(?m)^0x([0-9a-f]+)\n", out)
    for addr, block in zip(rows[1::2], rows[2::2], strict=True):
        lines = block.strip().splitlines()
        symbols[int(addr, 16)] = [
            (k.split(".llvm.")[0], v.rsplit("/", 1)[-1].split(" ")[0])
            for k, v in zip(lines[::2], lines[1::2], strict=True)
        ]
    assert set(symbols) == set(addresses)
    return symbols


def classify(frames):
    # One bucket per sample. Check leaf to caller so that inlined routines
    # such as u3a_gain and _ch_node_git stay with their implementations.
    for name, file in frames:
        if name.startswith(("_frag_", "u3r_at", "u3r_vmean", "_mean_")):
            return "axis"
        if re.match(
            r"^(_ca_|_me_|u3a_).*(gain|lose|defer|increment|decrement|refcount)", name
        ) or name.startswith("_me_free"):
            return "references"
        if name.startswith(
            (
                "_cr_sing",
                "u3r_sing",
                "u3r_fing",
                "u3r_rift",
                "u3r_nord",
                "u3r_sung",
                "_cr_nord",
            )
        ):
            return "equality"
        if name.startswith(
            ("u3r_mug", "_cr_mug", "MurmurHash", "rotl32")
        ) or file.startswith("murmur3.c:"):
            return "hash"
        if name.startswith(("u3h_", "_ch_", "u3z_")) or file.startswith(
            ("hashtable.c:", "zave.c:")
        ):
            return "tables"
        if name.startswith(("_cs_", "u3m_sole", "u3a_take", "_ca_take")):
            return "take/sole"
        if name in (
            "_free_words",
            "_alloc_words",
            "_ifree",
            "_ialloc",
        ) or file.startswith("palloc.c:"):
            return "allocation"
        if name == "u3a_wed":
            return "equality"
        if re.match(
            r"^(u3a_|_ca_|u3i_).*(alloc|free|cell|waste|box|slab|slop|slaw|slim|slab|cons|split|attach|detach)",
            name,
        ) or name.startswith(
            ("u3i_defcons", "u3i_chub", "u3i_word", "u3nc", "u3nt", "u3nq")
        ):
            return "allocation"
        if name.startswith(("_cj_", "u3j_")) or file.startswith("jets.c:"):
            return "jet dispatch"
        if name.startswith(("u3q", "u3w", "_cq", "_cw", "_look_in", "_loot_in")):
            return "jet bodies"
        if name.startswith(("u3n_", "_n_")) or file.startswith("nock.c:"):
            return "bytecode"
    return "other"


def records(folder):
    info = json.loads((folder / "summary.json").read_text())
    vals = [
        r
        for h, b in read(folder / "tasks.bin")
        if info["start_ns"] <= h[0] and h[1] <= info["end_ns"]
        for r in struct.iter_unpack("<4i", b)
    ]
    assert len(vals) == info["samples"]
    assert info["dropped"] == info["unmatched"] == info["pending"] == 0
    return info, vals


def category(folder):
    info, rows = records(folder)
    mode = info["version"]
    binary = P / mode
    lo, hi = span(binary, "u3r_at")
    axis = [r for r in rows if lo <= r[0] < hi]
    n = len(rows)
    summary = {"samples": n, "axis_function": len(axis)}
    if mode == "pc":
        symbols = decode(binary, [r[0] for r in rows])
        cats = Counter()
        functions = Counter()
        unknown = Counter()
        sites = Counter()
        hot = Counter()
        for pc, *_ in rows:
            frames = symbols[pc]
            cat = classify(frames)
            cats[cat] += 1
            functions[frames[-1][0]] += 1
            if cat == "other":
                unknown[frames[-1][0]] += 1
            if cat == "bytecode":
                sites[frames[0][1]] += 1
            hot[frames[0][0]] += 1
        assert sum(cats.values()) == n
        summary.update(
            categories=counts(cats, 40),
            functions=counts(functions, 35),
            other=counts(unknown),
            bytecode=counts(sites),
            leaf=counts(hot, 40),
        )
    if mode == "detail":

        def name(tag):
            return jets[-tag] if tag < 0 else str(tag) if tag else "outside"

        def context(subset):
            return dict(
                closest=counts(Counter(name(t) for p, t, m, h in subset), 24),
                inclusive={
                    label: sum(bool(m & (1 << i)) for p, t, m, h in subset)
                    for i, label in enumerate(jets)
                },
                nearest_hint=counts(Counter(name(h) for p, t, m, h in subset)),
            )

        summary.update(context=context(rows), axis_context=context(axis))
    if mode == "axes":
        asm = (P / "axes.s").read_text()
        # Restrict to the loop of the direct-axis path. The first compare
        # with the cell tag follows the stores of the caller and argument.
        start = int(re.search(r"^\s*([a-f0-9]+):.*cmp.*\$0xc0000000", asm, re.M)[1], 16)
        stop = int(re.search(r"^\s*([a-f0-9]+):.*\bret\b", asm, re.M)[1], 16)
        assert lo < start < stop < lo + 256
        hits = [
            (a, caller)
            for pc, a, caller, ready in axis
            if start <= pc < stop and a > 0 and ready
        ]
        lines = decode(binary, [r[1] for r in hits])
        callsites = Counter()
        byfunc = Counter()
        lengths = Counter()
        axes = Counter()
        bydepth = {}
        for axis, caller in hits:
            frames = lines[caller]
            outer = frames[-1][0]
            fname = frames[0][0]
            site = fname + " " + frames[0][1]
            callsites[site] += 1
            byfunc[outer] += 1
            lengths[axis.bit_length() - 1] += 1
            axes[axis] += 1
            bydepth.setdefault(outer, Counter())[axis.bit_length() - 1] += 1
        summary.update(
            direct=len(hits),
            sites=counts(callsites, 30),
            by_func=counts(byfunc),
            depth=dict(sorted(lengths.items())),
            axes=counts(axes),
            by_depth={
                f: dict(sorted(c.items()))
                for f, c in bydepth.items()
                if sum(c.values()) >= 30
            },
        )
    (folder / "analysis.json").write_text(json.dumps(summary, indent=2) + "\n")
    return summary


if __name__ == "__main__":
    for f in sorted(P.glob("*/summary.json")):
        if f.parent.name.startswith("plain-"):
            continue
        category(f.parent)
        print(f.parent.name, flush=True)
