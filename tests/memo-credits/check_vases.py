"""Verify paired Groups builds using the read probe's offline Ford driver."""

import argparse
from hashlib import sha256
import json
from pathlib import Path

from report import parse, summarize


def check(base, test, controls):
    a, b = parse(base), parse(test)
    order = list(a)
    revs = list(dict.fromkeys(r for r, _ in order))
    assert revs == ["2", "3"] or revs == ["2", "3", "4", "5", "6", "7"]
    agents = [agent for rev, agent in order if rev == revs[0]]
    assert len(agents) == len(set(agents)) == 25 and "notes" in agents
    assert order == [(rev, agent) for rev in revs for agent in agents] == list(b)
    for path in controls:
        assert list(parse(path)) == order
    measured = [summarize(records) for records in (a, b)]
    out = {}
    for rev in revs:
        h = sha256()
        changed = []
        for name in agents:
            filename = f"{rev}-{name}.jam"
            content = (base / filename).read_bytes()
            assert content and a[rev, name]["mug"] == b[rev, name]["mug"]
            for path in (test, *controls):
                if content != (path / filename).read_bytes():
                    raise ValueError(f"{path} disagrees on {filename}")
            h.update(len(content).to_bytes(8, "little"))
            h.update(content)
            if rev != "2" and content != (base / f"2-{name}.jam").read_bytes():
                changed.append(name)
        row = dict(agents=len(agents), changed=changed, sha256=h.hexdigest())
        for label, result in zip(("base", "test"), measured, strict=True):
            row[label] = {
                k: result[rev][k]
                for k in ("ops", "kicks", "jets", "burns", "ford_hits", "ford_misses")
            }
        row["saved_pct"] = round(100 * (1 - row["test"]["ops"] / row["base"]["ops"]), 4)
        out[rev] = row
    return out


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("base", type=Path, help="counter run at 30-call admission")
    cli.add_argument("test", type=Path, help="counter run with credits")
    cli.add_argument(
        "controls", type=Path, nargs="*", help="other runs with jam output"
    )
    args = cli.parse_args()
    print(json.dumps(check(args.base, args.test, args.controls), indent=2))
