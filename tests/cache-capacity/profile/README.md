# Where the time goes with a larger memo cache

These are Groups compiles on a fake ship with the [existing Hoon arm](https://github.com/urbit/urbit/commit/94ddfa6395d145c35cca002f42e0ff789d0077dd) and [the two cache changes](https://github.com/yapishu/vere/commit/c954bd121485f358aa6611cad1de552367131a70). All three limits run the same binary. The [full-size pier measurements](../README.md) use the kernel in that pier.

## Wall time and work

The install starts on an uncached brass pill. The edit changes `++okay` in `sur/groups.hoon` from 4 to 5 on independent copies of a ship with Groups installed. Both finish with all 25 expected agents running and a successful Groups init query.

| Task | Entries | Seconds | Peak worker MiB | Temporary evictions | Bytecode dispatches |
|---|---:|---:|---:|---:|---:|
| Install | 50k | 110.49 | 327.10 | 3.99M | 18.54B |
| Install | 100k | 96.65 | 329.94 | 2.38M | 15.98B |
| Install | 200k | 92.74 | 361.19 | 1.63M | 15.22B |
| Shared edit | 50k | 62.40 | 337.57 | 3.48M | 10.97B |
| Shared edit | 100k | 47.19 | 337.55 | 1.83M | 8.47B |
| Shared edit | 200k | 43.77 | 340.45 | 1.29M | 7.93B |

Time and peak RSS are means of three [uninstrumented runs](../data/live.csv) per cell, rotating order on one core. The two extra 200k controls on a second core are separate. All three limits fill. The jump to 100k captures most of the time savings. Another 100k buys 3.9 seconds on install and 3.4 seconds on the edit.

The [counter build](../data/detail.csv) counts calls to `BURN()` and evictions returned by `u3h_put_get_with` inside `u3z_toss`. Counts come from one separate run at 50k and 100k and the mean of two at 200k. At 200k those runs agree exactly on evictions. Counter timings include the probes and are excluded from the wall times.

## Where to look next

**Start with the interpreter's fragment lookups.** A Nock axis describes a path of head and tail steps. Following those paths accounts for about a quarter of CPU samples in both tasks, even with 200k entries.

| Worker CPU samples at 200k | Install | Shared edit |
|---|---:|---:|
| Axis lookup | 24.6% | 26.3% |
| Bytecode execution and dispatch | 23.8% | 26.8% |
| Reference counts and release | 19.6% | 19.0% |

The [PC-only sampler](../data/pc.csv) assigns each sample to one category. It takes the first recognized implementation from the innermost inline frame outward. Percentages average the shares in two runs, at 1.7 and 2.7 ms of process CPU time per tick. Labels are approximate. For example, inlined code without a useful location can count toward its caller.

In a [separate caller probe](../data/axis.csv), `_n_burn` accounts for 87.7% of direct-axis loop samples on install and 90.4% on the edit. The 15 most sampled axes account for 58.5% and 56.6% respectively. Axes 12, 510 and 1020 recur near the top. These are CPU-weighted samples. A long path gets more chances to appear.

A useful experiment is to count lengths and common prefixes at `frag_in` and `flag_in` in [nock.c](https://github.com/yapishu/vere/blob/c954bd121485f358aa6611cad1de552367131a70/pkg/noun/nock.c#L2377-L2415). Measure how often successive lookups start at the same noun and retrace the same path before adding another cache. The caller probe resolves the interpreter more reliably than individual opcodes, so the share that can actually be removed is still unknown.

## Reading the samples

- [pc.patch](pc.patch) uses `ITIMER_PROF` only inside worker tasks. It records the program counter with a monotonic time window for the task. The analysis includes complete tasks between commit and the successful agent check. It rejects dropped records, overlapping sampled tasks and unbalanced context stacks.
- [detail.patch](detail.patch) adds dispatch and table counts, the closest outstanding temporary miss and an inclusive bit mask for selected compiler calls. The closest named contexts include `+rest`, `+mint` and `+mull`. These contexts include work done in children. Inclusive percentages overlap. Numeric labels are formula mugs for this fixture. The inclusive `bran` bit uses [the two Hoon 135 hint sites](https://github.com/yapishu/vere/blob/f5eadc76a96a4fed3338b8a276a07dff1dbd90ed/tests/reads/reproduce.md#L184-L188) with mugs 1816443593 and 811107421.
- [axes.patch](axes.patch) records the direct argument and return site in a separate build. The analysis restricts samples to the direct path in `u3r_at` after the stores. Verify the disassembly if the toolchain or target changes.
- [profiles.json](../data/profiles.json) contains the category counts, symbol names, caller breakdowns and per-run axis distributions. The instrumentation is only for Linux x86-64 fake-ship runs. [Reproduction steps](../reproduce.md) include the exact builds.
