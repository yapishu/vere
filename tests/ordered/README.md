# Sand zones and an append-only history of Arvo cores

**Keep the 4 MiB default.** A 2 GiB zone cuts mean install time by 3–5% on
three desks. The screen for building a recycling collector calls for 15%
less elapsed time, with a stop below 7%. All three point estimates fall
below 7%. The independent history experiment looks more promising. It
adds about 3 KiB per event on one ship and keeps every version accessible
by a root reference.

[Reproduce the tests](reproduce.md) · [Counts and revisions](results.json) ·
[Live runs](install.csv) · [Ford runs](ford.csv) · [Harness runs](harness.csv)

## Installs on develop

Unmodified Vere [b1a32152f3](https://github.com/urbit/vere/commit/b1a32152f3b718c5e1d4c5d50304fc2e132e83fd),
stock Hoon 135, Linux x86-64, Zig 0.15.2 ReleaseFast with LTO, 32-bit nouns.
Both settings use `--loom 33`. The only flag changing within each pair is
`--sand-zone 4` versus `--sand-zone 2048`.

| Desk | Pairs | 4 MiB | 2 GiB | Time saved | Median paired saving | Mean peak worker RSS |
|---|---:|---:|---:|---:|---:|---:|
| Hits | 48 | 2.357 s | 2.231 s | 5.4% | 4.0% | 182 → 599 MiB |
| Jars | 48 | 1.836 s | 1.738 s | 5.3% | 2.8% | 182 → 538 MiB |
| Harness | 4 | 73.68 s | 71.49 s | 3.0% | 3.4% | 483 → 3,424 MiB |

Each trial starts from a stopped fake ship copy. The clock covers local Clay
commit, install and the first Gall check with every expected agent running.
Boot, mount and file transfer are outside it. Hits issues watches to an absent
Pals agent at both sizes. These checks cover startup. Harness and Groups use
the same tlon-apps revision, `4cbb7afe2a13`.

Hits and Jars alternate order on one core per pair. Harness runs in parallel
on two cores that trade settings each round. Other jobs share the i7-12700K.
Savings use the ratio of mean times. Jars is noisy. The two sets of 24 pairs
give 9.1% and 1.5%. Resampling pairs gives descriptive 95% intervals of
3.4–7.7% for Hits and 1.6–9.7% for Jars. Keep the small gains in perspective.

The table uses small-desk copies with the Landscape fetch complete. Starting
from a fresh boot, the 16 parallel and 20 same-core pairs give 2.3% and 2.9%
on Hits, 4.9% and 3.9% on Jars. The initial fetch adds a 22 MiB receive event
that can overlap installation. All pairs, including slow runs, stay in the data.

## What fits in sand

Separate `U3_MEASURE=1` runs confirm an 8 GiB worker loom and zero skipped
roads. Hits fills 48 zones at 4 MiB and zero at 2 GiB. Jars fills 35 and zero.
Harness fills 225 and two. The first count includes five fills caused by
large counted blocks. A run after the Groups fetch finishes has 220 and none
of those five. Even with room in sand, large blocks can still use the counted heap.

In a separate Ford build of all three Harness agents, the bigger zone fills
once in each of the two slow agents. **81% of cell allocations still use
the counted heap.** Counting successful cell allocations in a diagnostic
binary gives the following split.

| Agent in desk order | 4 MiB in sand | 2 GiB in sand | 2 GiB counted |
|---|---:|---:|---:|
| harness | 32,325,752 | 353,444,686 | 1,177,130,072 |
| acp | 773,288 | 5,962,108 | 0 |
| harness-tlon | 15,138,920 | 217,116,012 | 1,259,951,620 |

The totals differ slightly by setting. The sand shares are 1.62% and 19.13%.
Across four timed pairs, Ford takes 89.00 s and 87.13 s, a 2.1% reduction.
The compile-only fixture uses an inactive desk over bundled Groups. The live
fixture has matching Groups and different cached work. Compare within pairs.

## First-touch cost

The compile probe calls Ford on each agent and compares the full jammed vases
after timing. All outputs match byte for byte. A second control touches free
loom pages before starting the clock. It still allocates linearly and never
recycles the zone.

| Compile | Pairs per condition | Normal 4 MiB → 2 GiB | Time saved | Pages prepared 4 MiB → 2 GiB | Time saved |
|---|---:|---:|---:|---:|---:|
| Hits | 24 | 1.164 → 1.146 s | 1.5% | 1.162 → 1.009 s | 13.2% |
| Jars | 24 | 0.778 → 0.798 s | −2.5% | 0.773 → 0.678 s | 12.3% |
| ACP alone | 12 | 0.209 → 0.211 s | −0.7% | 0.191 → 0.174 s | 8.7% |

With 2 GiB, preparing pages moves nearly all the minor faults out of the
interval, from about 108,000 to 2,000 for Hits and 93,000 to 1,850 for Jars.
The favorable times exclude that preparation. A recycling collector also
has to find roots held by jets, retain live objects and release counted
references. Neither the survival rate in Vere nor the cost of that work
is measured here.

## What each event adds

The [replay probe](history.h) follows the new Arvo core at each successful
event. It tracks home addresses until reuse, preserves sharing, and skips
subtrees already represented in history. This counts records a writer can
append using existing sharing. Equal values constructed separately can have
separate records. Cache entries and effects only matter when reachable
from the core.

| Bytes per event, 260,118 checked events | Median | Mean | p95 | p99 |
|---|---:|---:|---:|---:|
| All home take copies, including effects and caches | 1,884 | 4,371 | 10,540 | 50,248 |
| Copies from this event reached in the core walk | 1,592 | 3,799 | 8,336 | 49,316 |
| Newly represented core objects at stock sizes | 1,620 | 3,849 | 8,860 | 49,360 |
| Append-only records and version index | 1,244 | 3,058 | 6,812 | 37,628 |

Stock sizes include noun headers and payloads, excluding allocator rounding.
The history uses 12-byte cells, an eight-byte header per indirect atom plus
its words, and eight bytes per version for the root and end position. Direct
atoms fit in a reference. A node stores its mug and type at the end so a
single reverse walk can read the record lengths and mark older children.

The history adds **758.6 MiB** over this trace. At 18,000 events per day
that is **52.5 MiB per day**. The median of the first 11 complete days is
46.1 MiB. The busiest 24 hours add 207.9 MiB. A 56-day gap near the end
makes the full calendar average misleading. The largest 1% of events account
for 31.3% of bytes. The biggest single append is 9.8 MiB.

In separate fake-ship replays with background downloads complete, Hits adds
1.06 MiB and Jars 0.85 MiB. Harness adds 35.2 MiB across 43 events, including
30.9 MiB in one event. Allow room for large installs even on quiet ships.

## Checks and limits

The arena reproduces every logged state mug. The initial core, every
65,536th root and the final core also pass full structural comparisons,
including atom payloads. The separate count-only pass agrees on all 260,118
CSV rows. Timestamps and per-event records stay local.

| Versions retained at the end | Reachable records and version index |
|---|---:|
| Initial state and every event | 1,186.4 MiB |
| Latest 18,000 | 476.8 MiB |
| Latest 1,024 | 426.6 MiB |
| Latest only | 421.9 MiB |

Each row uses a reverse mark pass. No records move during the experiment.
The last 18,000 roots cost about 55 MiB over the latest core alone.
The in-memory prototype keeps stock Vere running alongside it. The table
excludes the live loom, address map, comparison scratch and mark bitmap.
The total process peaks at 2.93 GiB. The representation uses 31-bit word
offsets, so the arena has an 8 GiB ceiling.

For the first 16,384 events, the history appends 37.9 MiB. Stock Vere's
snapshot patches cover 153.5 MiB at one save, or 285.1 MiB at 1,024-event
intervals, excluding the empty exit save. Stock saves also cover caches
and allocator state. These are page and record counts. They establish no
disk throughput, startup or rollback speedup.

The next useful test is a durable append and recovery on a disposable
pier, including the cost to reconstruct caches and compact retained versions.
The experiment keeps the normal runtime and snapshot format intact.
