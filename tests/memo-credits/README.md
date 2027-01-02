# Keeping costly temporary memo results in Vere

With the [three cache and compiler PRs](#groups-with-all-three-prs) and
the default 50,000 entries, **the Groups Admin update takes 13.10 s.
Adding eviction credits cuts it to 7.31 s.** A fresh install drops from
121.27 to 108.43 s.
If another 18–36 MiB of worker memory is acceptable on this workload,
try `-C 200000` first. It beats the patch at 50,000 in all six direct pairs.
With 200,000 entries on both sides the patch adds little.

[Runtime change](https://github.com/yapishu/vere/compare/c954bd121485f358aa6611cad1de552367131a70...835aec28c139de956b305cac9baf58c3949dbaf8) · [Reproduce](reproduce.md) ·
[Measurements](data/) · [Why look at eviction?](https://github.com/yapishu/vere/tree/f5eadc76a96a4fed3338b8a276a07dff1dbd90ed/tests/reads)

## What changes

A temporary `~+` answer gets one extra chance per 16,384 arm calls spent
computing it, up to 16. If ordinary clock eviction picks that answer,
Vere spends one chance and reinserts it warm. Each reinsertion spends a
credit, including in a chain. Explicit trims ignore credits. The entry
limit stays fixed. Credits expire when the inner road returns.

Each eligible inner road allocates 1,024 32-bit slots on its first costly
answer. This is 4 KiB of payload before allocator rounding. Unlimited tables
and limits below 4,096 skip it. The slots hold mugs and credit counts.
Larger balances win conflicts. A mug collision can affect replacement.
A hit still requires full key equality. The inner road uses the same word
as the home road's hashcons size hint, keeping the image layout unchanged.

One [instrumented live run](data/usage-50000.json) records 4,477
reinsertions on Admin, 22,448 on the shared edit and 27,986 on install.
The longest chain is three. The theoretical bound is 16,384, the sum of
all slot balances. At [200,000 entries](data/usage-200000.json) the same
cases have 524, 2,720 and 3,828 reinsertions.

The threshold is a [heuristic](data/cutoffs.json). Shifts of 10, 14 and 18
save 9.8%, 10.4% and 9.4% of interpreter dispatches on the initial build.
All three save 44–45% on a Groups log edit. The 29-bit counter wraps
and a slow jet can look cheap.

## Groups with all three PRs

Both builds use the [warm-bit fix](https://github.com/urbit/vere/pull/1330),
[30-call admission](https://github.com/yapishu/vere/pull/2) at
[c954bd1214](https://github.com/yapishu/vere/commit/c954bd121485f358aa6611cad1de552367131a70)
and Hoon 135 with the existing [`+squash-pure` arm](https://github.com/urbit/urbit/pull/7477).
The only runtime difference is the eviction policy and its bookkeeping.
Times are means of [four pairs](data/arm.jsonl) with swapped cores on an
i7-12700K, Linux x86-64 musl, ReleaseFast with LTO, 32-bit nouns, 8 GiB loom
and 4 MiB sand. Every trial uses its own copy of the same stopped fake ship.
The interval covers commit through activation. All 25 agents start and
the Groups init query succeeds.

| Work | Parent s | Credits s | Time saved | Pairs faster |
|---|---:|---:|---:|---:|
| [Admin role lookup](https://github.com/tloncorp/tlon-apps/pull/7366) | 13.10 | 7.31 | 44.2% | 4/4 |
| Groups log text | 13.44 | 7.81 | 41.9% | 4/4 |
| Search limit | 15.69 | 14.43 | 8.0% | 4/4 |
| Search comment | 15.25 | 13.69 | 10.2% | 4/4 |
| Shared `++okay` | 66.29 | 54.87 | 17.2% | 4/4 |
| Docket version | 1.36 | 1.49 | −9.4% | 1/4 |
| Fresh install | 121.27 | 108.43 | 10.6% | 4/4 |

[Eight more pairs at matching placements](data/aligned-default.jsonl)
take 12.18 and 6.88 s on Admin. Credits win all eight, saving 43.5%.
Docket splits four pairs each, at 1.46 and 1.51 s. Starting RSS varies
by up to 119 MiB between the two docket workers. The [direct capacity pairs](data/wide.jsonl)
compare workers with closer starting sizes.

The Admin edit uses both versions of `app/groups.hoon` from the linked fix.
The other 733 files stay pinned. The other edits are synthetic.
The docket changes no compiled vase. [Eight further pairs](data/docket.jsonl)
take 1.35 and 1.34 s with identical mean worker CPU time.

In the Admin [offline compile](data/role-arm.json), dispatches fall from
1.804 billion to 942 million. Of the 862 million saved, [640 million](data/role-arm-bran.json)
fall inside outermost `+bran:ut` temporary misses of at least 1,024 dispatches.
[Five repeated large misses](https://github.com/yapishu/vere/blob/f5eadc76a96a4fed3338b8a276a07dff1dbd90ed/tests/reads/data/role-stack/roads.json)
on a full road [fall to zero](data/role-arm-roads.json). This subset requires
a matching prior formula, subject and answer and at least 2²⁴ dispatches.
The rule uses call count alone to assign credits. The read probe runs
separately. Its [Admin](data/role-arm-reads.json) and [main](data/arm-reads.json)
measurements put the share of dispatches matching the prior build at
72.0% on Admin, 59.4% on search and 46.4% on the shared edit with credits.
Those shares on the parent are 81.4%, 62.8% and 48.4%. The probe
weights each dispatch equally and excludes work inside native jets.
These percentages measure repeated work and do not predict elapsed time.

## What the cache size buys

The [Admin sweep](data/capacity.json) uses four orders on one core.
[Another four orders](data/capacity-rss.json) reset worker peak RSS after
boot. The second series includes one 358 MiB peak at 200,000 entries.

| Configuration | Mean s | Median update peak MiB |
|---|---:|---:|
| Parent, 50,000 | 13.47 | 304.4 |
| Credits, 50,000 | 7.86 | 304.4 |
| Parent, 100,000 | 6.91 | 309.0 |
| Parent, 200,000 | 5.86 | 322.9 |

[Direct pairs](data/wide.jsonl) compare 200,000 parent entries with 50,000
using credits. The parent takes 5.12 vs 7.08 s on Admin, 45.03 vs 53.20 s
on the shared edit and 93.03 vs 101.55 s on install. Its mean peak RSS
during these operations is 18.5, 33.1 and 36.1 MiB higher. With
[both limits at 200,000](data/both-wide.jsonl), credits take 1.0–1.5%
longer on these three cases, two pairs each. That difference disappears
at [matched code placements](data/aligned-wide.jsonl), eight pairs per case.
Admin takes 5.12 vs 5.06 s, the shared edit 42.73 vs 42.48 s and install
88.80 vs 88.82 s. The median paired savings are −0.02%, 0.43% and 0.10%.

The flag works on [Vere develop b1a32152f3](https://github.com/urbit/vere/commit/b1a32152f3b718c5e1d4c5d50304fc2e132e83fd)
alone. Raising `-C` from 50,000 to 200,000 takes the Admin edit from
[86.94 to 76.41 s](data/develop-stock.jsonl) with unmodified Hoon 135
(two pairs) and from [20.14 to 8.34 s](data/develop-arm.jsonl) with
the Hoon PR (four pairs). That costs 27.6 and 15.4 MiB of mean update
peak RSS respectively. The peak includes other worker allocations and
can vary substantially between runs. Starting RSS also differs by 118 MiB
in one of the two unmodified-Hoon pairs.

## Other desks

[Four release pairs](data/desks.jsonl) and [eight address-matched pairs](data/aligned-desks.jsonl)
install each desk on fresh copies of a ship with unmodified Hoon 135 and
Groups installed. Both policies use 50,000 entries.

| Desk | Release parent → credits, s | Matched parent → credits, s | Reinsertions |
|---|---:|---:|---:|
| Harness | 65.56 → 66.24 | 61.49 → 61.46 | 10,520 |
| Hits | 2.34 → 2.41 | 2.43 → 2.51 | 0 |
| Jars | 1.84 → 1.84 | 1.82 → 1.83 | 1 |

[A separate counter run](data/usage-desks.json) sees 805,018 evictions
on Harness. Saving some of those entries has little effect on install
time. The median paired peak increase is 4.05 MiB on the matched builds,
with a maximum of 30.8 MiB. Jars sees 1,076 evictions and Hits sees none.

Hits takes an extra 74 ms on average in both series. In [16 more pairs](data/hits-repeat.jsonl)
at one matched address, credits win nine and save 27 ms on average.
[The same binary against itself](data/hits-self.jsonl) ranges from 119 ms
faster to 154 ms slower across 16 pairs. These results give no consistent
direction for Hits.

## Replay

The [two release binaries](data/replay.jsonl) take 60.67 and 61.63 s
for events 95,002 through 111,385. Credits lose all eight pairs by 1.59%
on average, over a 1% budget. Two [counter runs](data/replay-usage.json)
agree on 12,616,838 offers, 950 credit arrays and zero evictions. The
cache policy never changes an answer retained during this replay.

The GC marker shifts [the interpreter and several hot functions](data/plain-symbols.json)
by 96 bytes. Adding the marker and road union alone to the parent shifts
[the mean from 54.76 to 56.37 s](data/baseline-replay.jsonl).
Comparing that build to credits at the same interpreter address yields
[55.97 and 55.69 s](data/matched-replay.jsonl). Both controls use four
swapped pairs. The marker can move code even on runs that never need it.

Across [64 further replays](data/placement.jsonl) at [four matched code
placements](data/symbols.json), the marker control averages **58.42 s**
and credits **58.29 s**. Mean CPU times are 58.41 and 58.29 s.
Credits take 0.23% less wall time. Across four pairs of rounds, savings
are +0.33%, +0.79%, −0.13% and −0.10%. That clears the 1% average budget.
There is no measurable average cost on this log. Individual builds can
still regress. Each replay completes its 16,384 event mug checks.

## Checks and limits

* All **400** compiled vases match byte for byte between the two policies
  within each kernel, including both type and value. The comparisons cover
  [Admin](data/role-arm.json) and [main](data/arm.json) on the arm and
  [Admin](data/role-stock.json) and [main](data/stock.json) on unmodified
  Hoon. They include a counter build without LTO and a Ford driver with LTO.
  The number of Ford hits and misses also agrees.
* The [hint counts](data/hints.json) match except for fewer fast checks.
  The probes see no prints or scries on these compiles. Eviction changes
  which hints run. Matching outputs on this input cannot establish safety
  for effectful code in general.
* [With unmodified Hoon 135](data/stock.jsonl) and the same two Vere
  policies, Admin, search, shared and install take 4.3–4.7% less time with
  credits, two pairs each. An Admin pair shows a 19.5 MiB higher worker
  peak. The [exploratory runs](data/screen/) include a 24.2 MiB increase
  on one shared edit. Four repeats of the same edit stay within 0.2 MiB.
  Entry count does not bound the size of the nouns an entry keeps alive.
* The [screen](data/screen/) uses a probe without the debug GC mark.
  The final [Nock tests](https://github.com/yapishu/vere/blob/835aec28c139de956b305cac9baf58c3949dbaf8/pkg/noun/nock_tests.c) cover that mark,
  the threshold, saturation, expiry, collisions, nested roads and explicit
  trimming. All 24 test programs pass with 32-bit nouns. With 64-bit nouns,
  23 pass as built. Linux refuses the 1 TiB virtual mapping in
  `palloc-test`. The same test passes with `MAP_NORESERVE` in a test-only
  build. The branch keeps the default mapping flags.
* A [32 → 64 → 32 round trip](data/roundtrip.json) runs live updates on
  copies of a fake ship. Both migrations complete, the parent build can
  reopen the result and every step passes the agent and init checks.
