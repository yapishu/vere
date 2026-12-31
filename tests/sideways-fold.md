# Sideways evaluation of a binary stencil fold

The opt-in fold cuts median wall time for the desk rebuild from 272.59 s
to 184.00 s across two trials per build, a 32.5% reduction over stock
Vere and 13.3% over [branch memo](https://github.com/yapishu/vere/blob/research/nock-branch-memo/tests/branch-memo.md).
Peak RSS on that workload rises by 776 KiB (0.22%) from stock.
This result applies to a particular fold and fixture.

The [independent call profile](https://github.com/yapishu/vere/blob/research/nock-sideways-width/tests/sideways-width.md)
puts 36.18% of instrumented rebuild poke time in same-program groups
of at least 16 calls. It motivates an experiment in one hot arm.
Actual speed measurements use separate binaries without the profiler.

## How the fold runs

1. At an interpreted axis-2 kick, match the two tag tests, full leaf
   return, recursive calls, gate constructors and union call of
   `squash:musk`. Require the recursive sites to resolve to the same
   program with the same context. Verify each constructor and its
   optional cached registration. The final site must select the live,
   trusted `u3wdi_uni` jet. Finder paths for changing samples have
   to follow the context past those samples. Cold or unfamiliar sites
   keep running normally.
2. Project the tags for a frontier of calls, classify the tags, then
   project left and right children in separate passes. The interpreter
   uses a fixed C implementation of these instructions. Each distinct
   noun address indexes one lane in a temporary table. Two references
   to a child create two dependency edges even when both belong to one
   parent. No result is cached across batches.
3. Schedule the parents whose two children are ready. Check all shapes,
   the 4,096-address limit, the 1,024-wide expansion and reduction limits,
   and the leaf conditions before starting any merges. Failed probes
   leave the scalar evaluator in charge. The excluded arm may contain
   arbitrary code, including logging and crashes, so any lazy tag
   rejects the probe.
4. Retain the full leaves and reduce in dependency order. Only empty
   and equal identities apply when a single nonzero value is present.
   Multiple distinct nonzero values require singleton sets and at most
   16 leaf addresses. The native jet implementation handles unequal
   nonempty unions with the original operand order. Release all owned
   values except the root product.

The worker has one static scratch array (172,080 bytes on 32-bit nouns).
It holds
borrowed addresses during inspection and roots no nouns between probes.
The probe is disabled on the home road and with tracing or debug
instrumentation. The experiment does not replay arbitrary failed Nock
calls. It limits eligibility up front to avoid running effectful or
unrecognized branches. Allocation failure, interrupts and memory
exhaustion can still differ. The tests cover observable examples and
saved states, without establishing equivalence on all possible inputs.

## Results

Median wall seconds include process startup. Each column uses the same
fixture, optimization level and noun size for that row. Cold playback
starts from a log without a checkpoint and includes the rebuild. The
OS page cache stays warm. The rows overlap and cannot be added.

| Workload | LTO | Trials each | Stock | Branch memo | Batch |
|---|---|---:|---:|---:|---:|
| Rebuild, event 16 | Off | 2 | 272.590 | 212.185 | 184.000 |
| Cold through 16 | On | 1 | 305.730 | 257.300 | 224.520 |
| Events 17–143 | Off | 6 | 4.330 | 4.515 | 4.480 |
| Events 17–143 | On | 6 | 4.260 | 4.370 | 4.375 |
| Shared stencil, depth 22 | Off | 6 | 1.851 | 0.308 | 0.312 |
| Fresh tree, depth 18 | Off | 6 | 0.453 | 0.460 | 0.387 |
| List fold, 500,000 items | Off | 6 | 0.351 | 0.347 | 0.345 |

[Individual measurements](sideways-fold.json) include wall seconds,
CPU seconds (user plus system) and peak RSS in KiB. The eval and suffix
runs use one warm-up triplet followed by all six permutations on a
single pinned core. The rebuild runs use dedicated P-core affinities
on a shared host, with some trials overlapping. Stock takes 263.74 and
281.44 s, memo takes 206.27 and 218.10 s, and batch takes 182.62 and
185.38 s. The cold comparison starts all three on separate P-cores.
That one cold run takes 26.6% less time than stock and 12.7% less than
memo. Its peak RSS is 373,840 KiB versus 373,052 KiB for stock. Treat
small differences as uncertain.

The post-rebuild replay takes 3.5% longer without LTO and 2.7% longer
with LTO on these medians. An instrumented pass accepts zero batches
on this suffix. The measurements show no general replay benefit.
For scale, evaluating the literal `42` alone takes a median 0.299 s on the batch binary in a
separate six-run check. Process setup dominates the remaining shared
fold time. Memo and batch are close there. The fresh tree saves
14.7% over stock.

### What accounts for the improvement

On the shared input the fast path sees only three distinct lanes per
frontier after deduplication. The fresh tree reaches 1,024. A separate
instrumented rebuild reports 5,628,903 distinct lanes and 5,269,101
duplicate edges in the first 40,000 accepted batches. Of these, 4,601
have an expansion frontier at least 16 wide. The counter reports partial
totals every 10,000 batches after the first 31.

| Rebuild control | Trial 1 (s) | Trial 2 (s) |
|---|---:|---:|
| Retain duplicate calls | 220.51 | — |
| One item at a time, deduplicated | 190.88 | 182.27 |
| Batched projections, deduplicated | 184.41 | 185.46 |

Keeping duplicate calls costs substantially more in the single trial.
It also changes how often the bounds force a fallback. Across the two
matched pairs, projection order changes the sign of the difference.
The gain over stock belongs to the combined specialization and reuse
of results. These data do not establish an independent advantage for
instruction-at-a-time execution or justify a general VM scheduler.

The controls add `-Dcopt=-DU3_SIDEWAYS_REPEAT` to assign a fresh lane
to each occurrence, or `-Dcopt=-DU3_SIDEWAYS_SCALAR` to project both
children of one node before advancing. Use only one control at a time.
The latter keeps address deduplication, breadth-first discovery,
eligibility and dependency-ordered reduction. It changes the projection
order and can also change the insertion order of table entries. The first
pair uses a nested loop for the scalar control and the second uses
the single loop in this branch. Each pair runs concurrently on two
separate P-cores.

## Reproduction

Use Zig 0.15.2 on x86-64 Linux. The measurements use an i7-12700K,
musl, ReleaseFast and 32-bit nouns. The stock revision is
`b1a32152f3b718c5e1d4c5d50304fc2e132e83fd`, the memo revision is
`5f5767963aca430b5f8400f9e146b0ea130e0e76`, and this branch compiles
the batch path out by default. Run each build on its indicated revision,
keeping the outputs in the same temporary directory. Omit
`-Dno-lto=true` on all three for the LTO group.

```sh
out=$(mktemp -d)
# Stock
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/stock"
# research/nock-branch-memo
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_BRANCH_MEMO -p "$out/memo"
# research/nock-sideways-fold
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_SIDEWAYS_FOLD -p "$out/batch"
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_SIDEWAYS_FOLD -Dcopt=-DU3_SIDEWAYS_STATS -p "$out/stats"
zig build nock-test jets-test soft-test -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_SIDEWAYS_FOLD
bin=x86_64-linux-musl/urbit
taskset -c 8 python3 tests/bench-sideways.py "$out/stock/$bin" "$out/memo/$bin" "$out/batch/$bin" --counters "$out/stats/$bin"
```

The script requires GNU time. The optional counters check eligibility,
duplicate removal and the full frontier. The measured binaries leave
those counters off. Nock, jets and soft tests pass on both noun widths
(use `-Dvere64=true` for wide nouns). Differential eval checks include
three singleton sets, uneven sharing, larger sets, captured contexts,
256 log messages from a lazy leaf and a deliberate %exit. All products
and stderr match stock.

The external fake ~zod fixture has SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`
for `.urb/log/0i0/data.mdb`. Use disposable copies, with mug checks
enabled. Create the common stock seed with `play -y -f -n 15 PIER`.
Time `play -y -n 16 PIER` from copies of that seed. Use fresh copies of
the stock event-16 checkpoint for `play -y -n 143 PIER` and start cold
runs from the log with `play -y -f -n 16 PIER`. Run stock `cram --yolo`
separately and compare `.urb/roc/EVENT.jam` byte for byte.

The rebuild runs, cold runs and control runs match at 16. The final
suffix triplets match at 143, as does stock resuming a batch checkpoint
from event 16. These checks leave mug verification enabled.

| Event | Stock rock SHA-256 |
|---|---|
| 16 | `ff875249d4d155c3aea0881767c056f119c1fc9ce440af1bba69646759361645` |
| 143 | `e24577229d5aa9e2fd526c763af0c68d40f4e880593c83620325d61e383631f4` |
