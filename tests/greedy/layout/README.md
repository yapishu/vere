# Replay cost of temporary memo admission without LTO

See the [full LTO comparison](lto.md) for the Linux release flags and
the schedule that balances all four placements in each round.

**Keep the original packed counter.** On 16,384 real events, the 30-call
cutoff takes 67.53 s against 67.56 s for Warm when each code placement
gets equal weight. Both variants meet the 1% replay budget. Moving the
counter and memo handling out of the loop makes the interpreter smaller
but gives no clear speed benefit.

## Four placements

Each cell is the mean wall time in seconds over three runs. Percentages
compare each variant to Warm at the same padding. The last row compares
the means of all twelve runs per build. [Raw data](results.json) includes
the CPU assignments and times, disassembly checks and unpadded controls.

| Padding | Warm | Packed 30 | vs Warm | Out of loop | vs Warm |
|---|---:|---:|---:|---:|---:|
| 0 B | 65.86 | 67.48 | +2.46% | 68.54 | +4.07% |
| 16 B | 68.46 | 69.70 | +1.81% | 68.88 | +0.62% |
| 32 B | 67.83 | 66.51 | −1.94% | 67.26 | −0.83% |
| 48 B | 68.09 | 66.43 | −2.45% | 66.22 | −2.75% |
| **Mean** | **67.56** | **67.53** | **−0.05%** | **67.73** | **+0.25%** |

Warm spans 3.95% from its fastest to its slowest placement. Packed 30
loses at two offsets and wins at two. The [2.06% slowdown](../stacked.md#replay)
on a single build is within the spread here. CPU time gives similar
means at −0.05% and +0.24%. Core assignments and host load also vary
between offsets, so this test cannot assign the entire spread to layout.

## Plain builds

The production configurations omit the padding patch entirely. These
controls run six times each, once per physical core. All 54 timed replays
pass their mug checks.

| Version | Wall s | CPU s | Wall vs Warm |
|---|---:|---:|---:|
| Warm | 63.92 | 63.91 | — |
| Packed 30 | 65.76 | 65.75 | +2.87% |
| Out of loop | 66.60 | 66.60 | +4.19% |

**Both plain builds exceed the 1% budget.** Packed 30 averages
0.82%, 1.72% and 6.31% slower in the three concurrent rounds.
The zero-byte placement also costs Packed 30 2.46% against Warm.
The direction matches the independent nine-comparison result.
This is a repeatable downside for this build. A test of the exact
release binary matters before shipping. There is no padding in the
[submission branch](https://github.com/yapishu/vere/tree/perf/temporary-memo-admission).

## Instruction counts

Callgrind counts guest instructions during the final 512 events,
110,874 through 111,385. Each build starts at a copy of the same
checkpoint through 110,873. All three pass the final mug check.

| Version | Instructions | vs Warm |
|---|---:|---:|
| Warm | 52,063,851,681 | — |
| Packed 30 | 52,099,249,122 | +0.068% |
| Out of loop | 52,174,438,018 | +0.212% |

Packed 30 also uses [0.08% more instructions in the first 512 events](../stacked.md#replay).
Neither slice shows a large increase in work. This measurement excludes
the intervening events and says little about the cost of each instruction.

## Groups

One fresh install and one update compare the plain out-of-loop build
with Warm. All four runs start 25 agents and pass the init scry.
Times cover local commit through activation.

| Workload | Warm s | Out of loop s | Time saved | Peak worker MiB, warm / out |
|---|---:|---:|---:|---:|
| Install | 244.45 | 237.96 | 2.7% | 321.7 / 323.9 |
| Update | 244.71 | 232.76 | 4.9% | 425.2 / 424.5 |

[Packed 30 against Warm](../stacked.md) saves 5.7% on install and 6.6%
on update in separate trials. These measurements support a benefit on
Groups for both implementations. Different host loads and one pair per
operation for Out limit the comparison between implementations.

## What the binaries contain

All three versions start with [warm hits](https://github.com/yapishu/vere/commit/a4a3079ae9).
[Packed 30](https://github.com/yapishu/vere/commit/c954bd1214) counts bytecode
arm calls inside the interpreter. The [out-of-loop variant](out-of-loop.patch)
moves the increment to `u3j_site_kick` and the tag and save logic to two
out-of-line functions. The interpreter is the only caller of
`u3j_site_kick`. Both policies use the same cutoff and packed counter.
The out-of-loop build passes the Nock, equality and hashtable suites
with 32- and 64-bit nouns.

| Version | Plain `_n_burn` bytes | Difference from Warm |
|---|---:|---:|
| Warm | 12,778 | — |
| Packed 30 | 13,018 | +240 |
| Out of loop | 12,698 | −80 |

The [padding patch](layout-pad.patch) inserts a jump at the halt label,
then 0, 16, 32 or 48 skipped bytes. All four offsets execute that jump.
Plain builds omit the patch. Each linked loop starts at `0x12b2340`.
The padding starts 178 bytes into the loop. [The check](check.py)
removes only the skipped NOPs, adjusts local branch offsets, compares
symbolic targets for relative references and checks all 96 dispatch
table slots. Within each version the four instruction streams match
after normalization. Rebuilding independently with the reproduction
script gives identical disassembly for each of the 15 loops.

## Reproduce

On the research branch, use a clean runtime checkout with the two
commits above available locally. The [build script](build.sh) applies
each diff in place and reverses it on exit. It builds ReleaseFast,
32-bit nouns, LTO off. The measurements use Zig 0.15.2 on Linux
x86-64, GNU binutils and an i7-12700K. The event log stays private.

```bash
dir=tests/greedy/layout
out=$(mktemp -d)
bash "$dir/build.sh" "$out/build"
cp -r "$seed" "$out/build/seed"
TMPDIR="$out" python3 -B "$dir/run.py" "$out/build" tests/admission/replay.py
```

Use a stopped checkpoint through event 95,001 as `seed`. Each trial
plays through event 111,385 from a separate copy with `--loom 32`.
The timer uses the first playback announcement and final event
completion, excluding startup and the final save. For another log,
adjust the two event bounds in [run.py](run.py). Allow room for six
copies and adjust the CPU lists to use separate physical cores.

Six processes run concurrently. Each round has two groups of three
builds. Offsets 0 and 16 rotate over CPUs 0, 4 and 12. Offsets 32 and
48 rotate over CPUs 2, 6 and 14. Each version at a given offset runs
once on each assigned core, alongside both alternatives. Plain builds
rotate over all six cores. Padded and plain series run separately.
Other jobs overlap on separate cores of the same host. Cross-offset
ranges include host load and core effects. The within-offset comparisons
balance placement and share the same rounds.

For the late count, use Warm to advance the checkpoint to 110,873
and copy it for each version. Apply [count.patch](../count.patch) to
the plain configurations with the portable target and Callgrind headers
from [the count build](../build.sh). Run Valgrind 3.26.0 with
`--tool=callgrind --vex-iropt-level=0 --instr-atstart=no` and
`play --no-demand -y --loom 32 -n 111385`. Read the `totals:` field.
The markers bracket playback. The smaller LMDB mapping and eager paging
apply only to the count builds. Resuming from the later checkpoint can
change the starting cache state.

Use the [Groups procedure](../stacked.md#verification-and-reproduction)
with unmodified Arvo `e1503d28f5`, Hoon 135, and the same assembled
Groups input at `4cbb7afe2a`. Warm and Out run concurrently on CPUs
8 and 10 for the update and exchange cores for the fresh install.
