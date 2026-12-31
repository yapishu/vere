# Forking Ford for a Groups build

Four children achieve **1.91×** on the 24 agents in
[Groups](../squash/groups.md). This is below the 2× cutoff even
before the parent imports any results. Keep this as an offline
experiment. The branch leaves the production interpreter alone.

| Plan | Wall (s) | Total CPU (s) | Peak PSS (MiB) | Speedup |
|---|---:|---:|---:|---:|
| Serial, desk.bill order | 144.63 | 144.32 | 220.84 | 1.00× |
| Balance app source bytes | 91.51 | 283.91 | 478.56 | 1.58× |
| Balance transitive import bytes | 75.95 | 265.52 | 468.93 | 1.90× |
| Same import batches, build rail before fork | 75.89 | 160.48 | 418.50 | 1.91× |

Means of two runs on distinct i7-12700K performance cores, rotating
cores between runs. The cold import split has one performance-core
run. A separate efficiency-core run takes 118.80 s and is excluded
from the table. Concurrent trials and other work share the host.
[Measurements](results.json) include per-agent times, assignments,
summed RSS and hashes of the full jammed vases. All outputs match
the serial run byte for byte.

The first serial build spends 64 s on Groups and 12 s on Chat.
With the size split, Chat takes 55 s in another worker. Each batch
reaches the generated rail and its 359 mark imports. Building rail
once costs 38–40 s on the critical path. It cuts CPU substantially
but leaves the elapsed time close to the cold import split. The
import plan greedily groups overlapping dependency trees using the
largest single tree as the initial byte budget. Its fixed assignments
are specific to this desk.

## Method and limits

Start with the [patched Hoon 135](../squash/squash-pure-arm.patch)
and a stopped fake zod with the Groups files committed but inactive.
The probe uses Clay's %ca scry to call Ford's +build-file on each
agent on one inner road. Each worker shares memo entries across its
own scries. This isolates compilation from Gall activation, separate
mark builds and the additional Notes agent started by Channels.

The offline grab process checks that it has one thread. It uses
private loom pages, forks on the active road and exits without
saving. The clock includes any rail prebuild, fork, scheduling and
compilation up to the last worker finishing. The driver samples Linux
PSS across parent and children every 100 ms to apportion shared pages.
CPU sums user and system time. Pier loading and the output check are
outside the interval. Workers retain all products until the barrier
then jam them for comparison. The parent never imports these nouns.
This tests neither a production fork hint nor merging child caches,
ordered effects or crash recovery.

## Reproduce

Use the [Groups instructions](../squash/groups.md) for the assembled
desk, stock binary, and the arm variant's fresh pier. Use only a
disposable fake ship. The probe patch is for Linux x86-64 with
32-bit nouns. Select available CPU numbers below 64.

```sh
set -e
python3 -B tests/squash/groups.py "$vere" "$out/arm/fresh" "$desk" "$out/stage" 8 stage
git apply tests/ford/probe.patch
cp tests/ford/bench.h pkg/vere/ford-bench.h
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/probe"
git apply -R tests/ford/probe.patch
unlink pkg/vere/ford-bench.h

trial() {
  name=$1
  shift
  python3 -B tests/ford/trial.py "$out/probe/x86_64-linux-musl/urbit" \
    "$out/stage/zod" "$out/$name" "$@"
}
trial s1 serial 4
trial z1 size 6 8 10 12
trial dep2 imports 10 12 4 8
trial w1 warm 8 10 12 6
for name in z1 dep2 w1
do
  for agent in $(grep -oE '%[a-z-]+' "$desk/desk.bill" | tr -d '%')
  do
    cmp "$out/s1/$agent" "$out/$name/$agent"
  done
done
```

## Unchanged imports

The 50 first-parent changes touching desk/ through tlon-apps
`808ab970f9c1` include 46 updates confined to desk.docket-0 and
one change to the Groups agent and its tests. Three changes touch
existing shared Hoon files. For each version, stage the desk as above
and use the same %ca scry on the relevant library and structure paths.

| Change | Existing imports with different jammed vases | Source difference |
|---|---|---|
| 72ebb51068d6 | lib/rail, lib/steward/models-json, sur/steward/models | New marks, JSON arms and model types |
| a170c018e8b7 | lib/search, sur/search | Document metadata and gate samples |
| 50b6230d8b32 | lib/search | New query-scope type and chat case |

The [hashes](results.json) use the parent of the first change and the
three source revisions. Intermediate edits leave these inputs alone.
The source diffs show changes beyond line numbers and dry arm bodies
in all six comparisons. No exact hits here. This is a small sample
of actual code changes. It cannot establish a general cache hit rate.
