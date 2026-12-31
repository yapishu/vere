# Memoizing branching Nock calls

The experiment asks how much repeated work disappears when recursion follows
shared subnouns. Clay's desk rebuild is a useful test. In `++squash:musk`,
a `%half` stencil recursively combines its left and right block sets, a
`%full` stencil supplies blocks, and a `%lazy` stencil can force a thunk.
Multiple paths can lead to the very same stencil.

## How the experiment works

Theorem 2 of *The geometry of Nock: routing maps, recursion and sharing*
bounds the distinct calls in a closed recursion with one moving argument.
The VM uses this observation to choose where to look for reuse. It has no
SKA dependency and makes no claim to recognize every eligible component
or to guarantee linear time. The
[two-state fold experiment](https://github.com/yapishu/vere/blob/0a6fa8832f4137643fd890371e875e867280da38/tests/nock-finite-folds.md)
identifies the same workload. Here the ordinary bytecode produces each
answer, which allows sets with three or more distinct leaf values.

* After dispatch, look for a non-tail axis-2 self call in a program with
  multiple call sites. A short slot at axis 12, 13, 26 or 27 followed by
  a sample edit is a cost heuristic. An accidental byte match cannot
  establish equality.
* After 16 eligible calls in one evaluation, allocate 1,024 direct-mapped
  slots on the child road. Index by sample identity and compare the entire
  gate by battery, sample and context identity. Retain the core so the
  key stays live and read its fields again after possible unification.
* Track up to 128 pending calls. Publish only on a successful return to
  the matching frame. A generation change invalidates both pending calls
  and stored results. Scries, logging, hint handlers, memo lookups,
  jet registration and native dispatch outside the trusted set union
  increment that generation. Free the table at evaluator return.
* Skip the home road, CPU profiling, tracing and RAM debugging. A bail
  discards the child road. No table survives into a checkpoint.

This is opt-in research. The effect checks need an independent audit,
especially for nested evaluation, jet state and future opcodes. The table
bounds the number of entries, while retained cores and products can keep
large graphs live. Direct mapping and identity comparison can miss reuse.

## Measurements

The rebuild uses **22.1% less CPU** across two pairs. Cold replay
through the same event uses **16.7% less CPU** in one pair. Peak RSS
on that run is 373,624 KiB versus 373,148 KiB for stock. The following
events show no clear speedup.

| Workload | Pairs | Stock CPU, s | Memo CPU, s | CPU change |
|---|---:|---:|---:|---:|
| Desk rebuild, event 16 | 2 | 252.80 | 196.94 | −22.1% |
| Cold boot through 16 | 1 | 294.92 | 245.67 | −16.7% |
| Events 17–143 | 6 | 7.085 | 7.190 | +1.3% |
| Shared stencil, depth 22 | 8 | 1.6481 | 0.2927 | −82.3% |
| Fresh tree, depth 18 | 8 | 0.4184 | 0.4232 | +1.3% |
| List fold, 500,000 items | 8 | 0.3236 | 0.3251 | +1.0% |

[Individual samples](branch-memo.json) give CPU seconds (user plus system),
elapsed seconds and, for replay, peak RSS in KiB. Times include process
startup. Changes are medians of paired CPU ratios. The two rebuild runs
use separate P-cores concurrently in one pair and the same core at
different times in the other. Boot and rebuild overlap and cannot be
added. Events 17–143 use a common stock event-16 checkpoint, alternating
order after a warm-up pair. Short runs on this shared machine are noisy.

An instrumented rebuild with LTO off records 30,487,527 hits, 4,741,870
recorded misses and 988,824 saves in evaluations that return normally.
30,193,251 hits have the sample tag `%full` and 278,442 have `%half`.
These are tag counts across programs. Attribution to a specific Hoon arm
requires a separate trace. The focused depth-22 walk has 75 hits and
63 saves in the walk itself. The unshared walk has 262,126 recorded
misses and zero hits.

## Reproduction

Use Zig 0.15.2 and an x86-64 Linux host. Measurements use an i7-12700K,
32-bit nouns, musl, ReleaseFast and LTO. The control is
`b1a32152f3b718c5e1d4c5d50304fc2e132e83fd`. This branch compiles the
experiment out by default.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -p "$out/base"
zig build -Doptimize=ReleaseFast -Dcopt=-DU3_BRANCH_MEMO -p "$out/memo"
base="$out/base/x86_64-linux-musl/urbit"
memo="$out/memo/x86_64-linux-musl/urbit"
taskset -c 2 python3 tests/bench-branch-memo.py "$base" "$memo" --pairs 8
zig build nock-test jets-test soft-test -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_BRANCH_MEMO
```

Add `-Dvere64=true` for the wide build. Add `-Dcopt=-DU3_BRANCH_STATS`
to the memo build for counters in stderr. Use uninstrumented binaries
for the comparison script, which checks stdout and stderr byte for byte.
The functional cases check 256 log messages from a shared lazy thunk,
an expected `%exit`, different captured contexts, and the three blocks.
The eval cases and Nock, jets and soft tests pass on both noun widths.

Replay requires a separate frozen fake-ship log. The 143-event ~zod
fixture has SHA-256 `f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`
for `.urb/log/0i0/data.mdb`. Use independent disposable copies for each
trial. Build the shared event-15 seed with stock `play -y -f -n 15`.
Time `play -y -n 16` from that seed, `play -y -f -n 16` from scratch
and `play -y -n 143` from the event-16 seed. Keep mug checking enabled.

Stock `cram --yolo` produces byte-identical rocks across the rebuild and
cold runs at 16, and across the warm-up and final timed pairs at 143.
Stock Vere also resumes the memo cold checkpoint through event 143
with the same bytes. These checks cover saved state. They cannot
establish that every intermediate effect is identical.

| Event | Rock SHA-256 |
|---|---|
| 16 | `ff875249d4d155c3aea0881767c056f119c1fc9ce440af1bba69646759361645` |
| 143 | `e24577229d5aa9e2fd526c763af0c68d40f4e880593c83620325d61e383631f4` |
