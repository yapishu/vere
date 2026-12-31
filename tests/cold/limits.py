"""Exercise forced cuts with long lists and many small pending subtrees."""
from pathlib import Path
from struct import pack
import subprocess
import sys
import tempfile


def check(path, width, depth):
    n = 0
    with path.open("wb") as f:
        tail = -1
        for _ in range(depth):
            left = -1
            for _ in range(width):
                f.write(pack("=IIii", 0, 1, -1, left))
                left = n
                n += 1
            f.write(pack("=IIii", 0, 1, left, tail))
            tail = n
            n += 1
    for limit, height in [(32, 16), (1024, 512), (16384, 4096)]:
        proc = subprocess.run([sys.argv[1], path, "1", "1", "1",
                               str(limit), str(height)], check=True,
                              text=True, capture_output=True)
        d = dict(item.split("=") for item in proc.stdout.split())
        assert int(d["cells"]) == n
        assert int(d["packed"]) <= 16 * n
        assert "forced cuts=0," not in proc.stderr


with tempfile.TemporaryDirectory() as directory:
    path = Path(directory) / "graph"
    check(path, 0, 100000)
    check(path, 100, 4097)
print("6 bounded layout checks pass")
