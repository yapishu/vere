# Temporary memo admission on top of warm hits

On Groups, the 30-call cutoff saves **14.8 seconds on a fresh install**
and **15.6 seconds per update** against the same runtime with hit tracking
alone. All three pairs favor the cutoff. [Individual measurements](stacked.json)
include worker CPU time, peak RSS, output hashes and the constrained runs.

| Groups | Warm hits, s | With cutoff, s | Time saved | Peak worker MiB, warm / cutoff |
|---|---:|---:|---:|---:|
| Install | 261.83 | 246.99 | 5.7% | 321.7 / 323.9 |
| Update 1 | 241.10 | 220.09 | 8.7% | 425.0 / 424.9 |
| Update 2 | 231.07 | 220.85 | 4.4% | 425.4 / 424.8 |

The two updates average 236.08 and 220.47 seconds, a **6.6%** reduction.
Each trial starts with a separate copy of a stopped fake zod. Installation
uses an uncached brass pill. The update replaces the bundled Groups desk.
Time runs from local Clay commit through the first successful check of
the live agents. It excludes boot and file transfer. Worker RSS includes
startup. All six runs show 25 live agents and pass the init scry.
The serial Ford check produces byte-identical jams for all 25 agents.

## What changes

* [Stock](https://github.com/urbit/vere/commit/b1a32152f3) is the develop baseline.
* [Warm](https://github.com/yapishu/vere/commit/a4a3079ae9) refreshes
  the clock bit on hits at every depth in every HAMT.
* [Combined](https://github.com/yapishu/vere/commit/c954bd1214) adds
  the cutoff to Warm. The comparison isolates the cost of admission
  and the savings from changing what stays in the cache.

For temporary memo hints and nine compiler jets, the runtime counts
bytecode arm calls during a miss, including nested calls. A result below
30 calls enters cold while space remains. A hit warms it. Once the cache
fills, a cheap result returns without displacing another entry. Expensive
results enter warm. Unlimited caches still accept every result.

A single 32-bit counter supplies the low 29 bits packed into the existing
cache tag on the Nock stack. No field is added per entry. Elapsed cost
wraps modulo 2²⁹, so exceptionally long computations can look cheap.
Call count is a proxy for work and can undervalue native jets. Changes in
what gets recomputed can affect how often diagnostic hints run.

## Small desk control

Twelve paired serial Ford compiles of Hits average 1.385 s on Warm
and 1.379 s on Combined. Combined takes longer in five pairs. Grouping
adjacent pairs to balance CPU placement gives changes from 2.3% faster
to 1.1% slower. Both agent outputs match byte for byte in all pairs.
The [multi-desk experiment](desks.md) puts the median cost on Hits at
0.45% with a different baseline. Neither test establishes a maximum
slowdown for small desks.

## Replay

Without LTO the [four-padding comparison](layout/) puts the mean
cost inside the 1% replay budget. The [plain controls](layout/#plain-builds)
show a 2.87% cost. The [Linux LTO test](layout/lto.md) measures the
same source with the release optimization flags.

With each build on each of three P cores once, Combined takes 3.22%
longer than Warm and 3.52% longer than Stock. It finishes last in
all three rounds. These results use a single layout per version.

| Schedule | Runs per build | Stock s | Warm s | Combined s | Change vs Warm |
|---|---:|---:|---:|---:|---:|
| Swap CPUs 4 and 6 | 2 | — | 62.38 | 63.28 | +1.44% |
| Sequential on CPU 14 | 2 | — | 72.69 | 73.16 | +0.64% |
| Rotate CPUs 4, 6 and 14 | 3 | 64.29 | 64.47 | 66.55 | +3.22% |
| Swap CPUs 0 and 2 | 2 | — | 64.03 | 65.64 | +2.51% |

All 21 runs pass mug checks for 16,384 events from 95,002 through
111,385. Across schedules, Combined takes longer than Warm in eight
of nine comparisons. Their overall means are 67.09 s and 65.74 s
respectively (+2.06%).

The sequential order is Combined, Warm, Warm, Combined.
Tests on the sibling thread overlap that series.
The three-way comparison balances CPU placement and measures both
baselines at the same time.

On the first 512 events, Callgrind counts 38,280,263,615 guest
instructions for Warm and 38,310,910,273 for Combined (+0.08%).
These counts cover only playback on portable builds with eager paging
and a smaller LMDB mapping. They give no breakdown of cycles lost to
memory access or instruction scheduling.

## Groups updates at 512 MiB

Each cell shows elapsed seconds on success or the number of OOM kills
in the scope on failure. The limit covers Vere, click and the Python
driver together. It does not shrink the loom.

| Round | Stock | Warm | Combined |
|---|---:|---:|---:|
| 1 | 2 kills | 2 kills | 1 kill |
| 2 | 238.24 s | 1 kill | 219.22 s |
| 3 | 1 kill | 2 kills | 1 kill |

Stock and Combined each pass once in three attempts. Warm passes none.
Every failure occurs while querying live agents after a successful
commit. The counters do not identify the killed process. These trials
give no evidence of a reliability advantage over Stock.

## Verification and reproduction

Use Linux x86-64, Zig 0.15.2, ReleaseFast with LTO off and 32-bit nouns
for timing. The machine is a shared i7-12700K. Jobs overlap. Each live
pair uses separate physical P cores and the second update swaps them.
All live ships use the default 2 GiB loom and 50,000 temporary entries.

1. Assemble the [pinned desks](desks.md#reproduce) with [desks.py](desks.py).
   The Groups input has 734 files from tlon-apps `4cbb7afe2a` and its
   pinned dependencies. Check the manifest against [the data](stacked.json).
2. Build the three commits above with
   `zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/bin/$v"`
   for `v` in `stock warm combined`. Use the [Groups procedure](upstream.md#reproduce)
   with unmodified Arvo `e1503d28f5`, Hoon 135, and the assembled desk.
   Use the same stock seed for all copies. Run Warm and Combined in
   pairs on CPUs 6 and 4 for install, then 0 and 2 and the reverse for
   updates. Give every copy a unique directory.
3. For constrained updates, run each driver in its own
   `systemd-run --user --scope --quiet --collect -p MemoryMax=512M -p MemorySwapMax=0`.
   Use disk-backed directories. Rotate Stock, Warm and Combined across
   CPUs 8, 10 and 12. Sample cgroup v2 memory.events, memory.peak and
   memory.stat every 150 ms while the driver runs.
4. For separate output checks, apply [the Ford probe](../ford/probe.patch)
   with [bench.h](../ford/bench.h) as `pkg/vere/ford-bench.h`. Follow
   the [serial checks](desks.md#reproduce) on inactive desks, using the
   fresh ship for Groups with `--notes` and the update seed for Hits.
   Compare the jam files directly. The live timing builds omit probes.
5. Use [replay.py](../admission/replay.py) with a separate copy of the
   same stopped checkpoint each time. For instruction counts only, use
   [count.patch](count.patch) and the count build flags in
   [build.sh](build.sh) with Callgrind 3.26.0. The private event log
   stays local.

The hashtable, Nock and equality tests pass with 32- and 64-bit nouns.
The Nock regression exercises a real memo hint, cold eviction, the
29/30 boundary, wrap and an unlimited table. The full 32-bit suite
passes. On 64-bit, Linux rejects the 1 TiB virtual mapping for
`palloc-test` with ENOMEM. That test passes separately with
`MAP_NORESERVE` on its mapping. All other 64-bit tests pass as built.
The candidate contains no mapping change.
