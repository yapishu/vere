# How much work repeats after one line changes in Groups?

**Keep the existing `+squash-pure` change. Look at eviction of expensive
temporary results next.** With that Hoon change and both Vere cache changes,
the measured overlap is 81% for a real Admin role fix, 63% for a search
edit and 48% for a shared type edit. None of the code edits meets the 90%
screen for a general 10× reduction in interpreter work.

[Reproduce](reproduce.md) · [All measurements](data/) · [Edits](stage.py)

## Three baselines

* **Develop** uses [Vere b1a32152f3](https://github.com/urbit/vere/commit/b1a32152f3b718c5e1d4c5d50304fc2e132e83fd)
  and [Hoon 135 at e1503d28f5](https://github.com/urbit/urbit/commit/e1503d28f5d9d0d5622d74eeb96d19e5c1b2ea56).
* **Squash** uses the same runtime with the existing
  [urbit/urbit#7477](https://github.com/urbit/urbit/pull/7477).
  The kernel source matches [94ddfa6395](https://github.com/urbit/urbit/commit/94ddfa6395d145c35cca002f42e0ff789d0077dd)
  byte for byte.
* **Stack** keeps that kernel and adds the
  [warm-bit fix](https://github.com/urbit/vere/pull/1330) and
  [30-call admission policy](https://github.com/yapishu/vere/pull/2)
  at [c954bd1214](https://github.com/yapishu/vere/commit/c954bd121485f358aa6611cad1de552367131a70).

Each cell gives **billions of interpreter dispatches in the update** and the
share inside calls with matching program, observed reads, length and result
in the first build. A matching parent covers its children once. Each edit
starts independently from a warm Ford cache. The initial builds take
43.91, 21.57 and 18.02 billion dispatches respectively for the main series.

| Single line | Vases changed / 25 | Develop | Squash | Stack |
|---|---:|---:|---:|---:|
| Admin role lookup | 1 | 17.824 · 98.2% | 2.576 · 87.1% | 1.804 · 81.4% |
| Search limit 64 → 63 | 4 | 5.169 · 81.2% | 3.896 · 75.6% | 2.377 · 62.8% |
| Log text in Groups | 1 | 17.920 · 98.1% | 2.487 · 86.8% | 1.793 · 81.7% |
| Comment in search | 4 | 5.033 · 81.3% | 3.829 · 75.1% | 2.364 · 62.4% |
| Shared `++okay` 4 → 5 | 16 | 36.694 · 82.1% | 14.246 · 53.9% | 10.601 · 48.4% |
| Docket version only | 0 | 0.041 · 85.9% | 0.041 · 85.9% | 0.041 · 85.9% |

The Admin row replays the one-line `app/groups.hoon` change from
[tlon-apps#7366](https://github.com/tloncorp/tlon-apps/pull/7366).
Both file versions match the corresponding Git blobs. The other 733 files
stay at the pinned fixture. The other edits are synthetic controls.
The docket is cheap despite its high percentage. A source comment can
change compiled bytes, including source locations.

On Develop the original `+squash` accounts for **86.2% of the Admin update**
and 61.5% of the shared edit. Counting this again as a new opportunity
would overstate the case for incremental evaluation.

## What remembering the previous build buys

On the stack, matching the **entire** subject and result already covers
81.6% of the Admin edit, 59.8% of search and 45.5% of the shared edit.
A call with the same input can follow a different trace when a memo hits.
This explains why the subject test can exceed the read test.

A second index starts empty on each edit. It recognizes only whole inputs
and answers from calls already complete within that edit. For a generous
estimate of what the prior build adds, take the union of the whole, read
and consumed-value tests with that local index, then subtract local coverage.

| Stack | Local repeats | Local or prior | Added by prior |
|---|---:|---:|---:|
| Admin | 79.9% | 90.6% | 10.7 points |
| Search | 62.8% | 77.8% | 15.1 points |
| Shared | 66.6% | 75.0% | 8.5 points |

This calculation looks back at completed calls. Skipping a parent can
remove work that populates another cache. Neither index pays for checking
dependencies or retaining products. The baseline fingerprint table alone
uses 8.25 GB of slot storage. The probe never returns an answer to Vere.

## The smaller target

`+bran:ut` converts a type into a seminoun. Its recursive loop has a
temporary `~+` memo hint. On the Admin update the following large misses
match a formula, complete subject and result in the first build. All occur
on one inner road with 50,000 entries at save. Each interval covers at
least 16,777,216 dispatches. Nested matches count once.

| Admin | Large misses | Distinct keys | Same-road repeats | Share in those repeats |
|---|---:|---:|---:|---:|
| [Squash](data/role-squash/roads.json) | 13 | 2 | 11 | 28.9% |
| [Stack](data/role-stack/roads.json) | 8 | 3 | 5 | 15.4% |

These five repeats alone account for 277 million dispatches. An eviction
policy can act on this work without keeping nouns across events. Simply
retaining the outer road's 109 temporary entries saves 172,981 dispatches
per edit on Develop and Squash, below 0.01% on each substantive edit.

## What the percentage means

This is a screen for repeat work at dynamic program boundaries. It
weights every bytecode dispatch equally. It excludes time inside native
jets and cannot establish purity, safe reuse, or a wall-time ceiling.
The 48.4% shared-edit result falls below the 50% stop line on the read
test. The more permissive union of prior-build tests reaches 55.9% there.
That sensitivity argues for testing specific cache changes on real edits.

The checks compare all 600 compiled vases byte for byte against separate
counter and uninstrumented-interpreter builds. The two runtime variants
on the same patched kernel also agree on all 200 vases. A second fingerprint
seed gives identical coverage on all 200 Squash requests. Separate live
trials install and update on fake ships, verify all 25 running agents
and query Groups init. Their single timings share a busy host.
