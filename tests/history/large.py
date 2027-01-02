"""Exercise a live atom and a skipped atom spanning more than two windows."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

binary = Path(sys.argv[1]).resolve()
bit = 1 << 31
length = (2 << 20) + 7


def words(*values):
    return struct.pack(f'<{len(values)}I', *values)


def ref(end):
    return bit | (end // 4 - 1)


def version(end):
    return words(ref(end), end // 4)


# Use fixed nonzero tags. This test checks the bytes and addressing.
pair = words(42, 7, bit | 1)
atom = words(0x12345678) * length + words(length, 2)
cut = len(pair + atom)
joined = words(ref(len(pair)), ref(cut), bit | 3)
first = pair + atom + joined
last = words(ref(len(pair)), 9, bit | 4)
data = first + atom + last
roots = version(len(first)) + version(len(first + atom)) + version(len(data))
with tempfile.TemporaryDirectory() as d:
    root = Path(d)
    (root / 'data').write_bytes(data)
    (root / 'roots').write_bytes(roots)
    for k, expected in [(3, data), (1, pair + last)]:
        args = ['data', 'roots', str(k), f'data{k}', f'roots{k}']
        subprocess.run([binary, 'pack', *args], check=True, cwd=d)
        assert (root / args[-2]).read_bytes() == expected
        assert (root / args[-1]).read_bytes() == (roots if k == 3 else version(len(expected)))
        subprocess.run([binary, 'check', *args], check=True, cwd=d)
