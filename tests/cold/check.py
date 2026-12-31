"""Check the layout against every legal cut for small random forests."""
from collections import Counter
from itertools import product
from pathlib import Path
from random import Random
from struct import pack
import subprocess
import sys
import tempfile

rng = Random(31)


def check(graph, mask, palloc, penalty):
    refs = Counter(j for _, edges in graph for j in edges)
    selected = {i for i, (bits, _) in enumerate(graph) if not bits & mask}
    parent = {j: i for i in selected for j in graph[i][1]
              if j in selected and refs[j] == 1}
    best = set()
    low = float("inf")
    for cuts in product([False, True], repeat=len(parent)):
        cut = dict(zip(parent, cuts))
        owner, depth = {}, {}
        for i in sorted(selected, reverse=True):
            if i not in parent:
                owner[i], depth[i] = i, 1
            else:
                p = parent[i]
                owner[i] = i if cut[i] else owner[p]
                depth[i] = depth[p] + cut[i]
        sizes = Counter(owner.values())
        cost = 0
        for k in sizes.values():
            b = 16 if k == 1 else (16 + 4 * (k + 1) + 15) & ~15
            cost += 1 << (b - 1).bit_length() if palloc else b
        score = 2 * cost + penalty * sum(depth.values())
        if score < low:
            best.clear()
            low = score
        if score == low:
            best.add((cost, len(sizes)))
    with src.open("wb") as f:
        for i, (bits, edges) in enumerate(graph):
            f.write(pack("=IIii", bits, max(1, refs[i]), *edges))
    result = subprocess.check_output([sys.argv[1], src, str(mask), str(palloc),
                                      str(penalty)], text=True)
    d = dict(field.split("=") for field in result.split())
    assert (int(d["packed"]), int(d["blocks"])) in best, (graph, result, best)


with tempfile.TemporaryDirectory() as temp:
    src = Path(temp) / "forest"
    for _ in range(120):
        g = [(rng.randrange(8), (i - 1, rng.choice([-1, -1, rng.randrange(-1, i)])))
             for i in range(rng.randrange(1, 12))]
        for mode in (0, 1):
            for weight in (0, 1, 4):
                check(g, rng.choice([0, 1, 3]), mode, weight)
print("720 layout checks pass")
