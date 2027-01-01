"""Locate the first differing observation in two cold library builds."""

import filecmp
from pathlib import Path
import sys

import numpy as np


def events(base, name, rev):
    return np.memmap(
        base / name / f"{rev}-lib-search.bin.events", dtype="<u4", mode="r"
    ).reshape(-1, 4)


def differences(base, prefix):
    a, b = [events(base, prefix + str(i), i) for i in (6, 7)]
    # Keep the two streams aligned only as far as the first changed decision.
    n = min(len(a), len(b))
    different = (a[:n] != b[:n]).any(axis=1)
    first = int(np.flatnonzero(different)[0])
    decision = int(np.flatnonzero(different & (a[:n, 1] <= 6))[0])
    for i in np.flatnonzero(different[: decision + 2])[:12]:
        print(
            prefix,
            i,
            *(
                f"{x[i, 3].tobytes().rstrip(bytes([0])).decode()} tag={x[i, 1]} value={x[i, 2]}"
                for x in (a, b)
            ),
            file=sys.stderr,
        )
    return first


if __name__ == "__main__":
    base = Path(sys.argv[1])
    if len(sys.argv) == 2:
        a = events(base, "cold6", 6)
        b = events(base, "cold6b", 6)
        assert filecmp.cmp(a.filename, b.filename, shallow=False)
        print(len(a), "unchanged observations match", file=sys.stderr)
        differences(base, "cold")
        index = differences(base, "norm")
        for rev in (6, 7):
            assert events(base, f"norm{rev}", rev)[index, 3].tobytes() == b"fork"
        print(index)
    else:
        assert sys.argv[2:] == ["members"]
        a, b = [
            [p.read_bytes() for p in sorted((base / f"set{rev}").glob("member-*.jam"))]
            for rev in (6, 7)
        ]
        assert len(a) == len(b) == 3 and len(set(a)) == 3 and sorted(a) == sorted(b)
        print("Normalized member order", [a.index(x) for x in b])
