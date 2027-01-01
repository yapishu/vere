# Can +mint reuse work across Groups edits?

**Stop at the trace experiment.** Across four source changes, the median
matching trace covers **0.58%** of the newer build's `+mint` instructions
and **0.56%** of its instrumented `+mint` time. The proposed stop threshold
is 15%, with 50% needed to build a cache. Even adding one comment changes
which branches the compiler takes.

## Rebuilds

Each percentage measures work inside the outermost matching calls.
“Candidate” requires a matching gene with source locations erased, goal,
compiler battery and vet flag. “Trace” also requires matching observations,
including nested calls. “Extra” counts the percentage points the trace
adds to coverage from matching the existing memo key across revisions.

| Edit | New +mint ops | Candidate | Trace | Extra | Trace time |
|---|---:|---:|---:|---:|---:|
| `72ebb51068d6` rail, marks and Steward types | 10.17B | 95.28% | 0.46% | 0.39 | 0.43% |
| `a170c018e8b7` search, including /sur | 3.93B | 98.51% | 0.70% | 0.63 | 0.70% |
| `0c5ac2c640d8` new Groups arm and body edits | 2.52B | 99.76% | 0.42% | 0.27 | 0.42% |
| `50b6230d8b32` query scope and chat case | 3.79B | 99.75% | 0.75% | 0.68 | 0.74% |
| Control, insert one comment | 4.10B | 100% | 0.68% | 0.61 | 0.67% |
| Control, change snippet lead from 64 to 63 | 3.78B | >99.99% | 0.79% | 0.72 | 0.77% |

The [50-commit sample](../ford/README.md#unchanged-imports) through
`808ab970f9c1` contains four source changes and 46 docket-only updates.
The median gives the four source changes equal weight. The controls
isolate edits that the sample lacks. A separate docket-only control
returns all four app vase mugs unchanged and repeats just 1.00M
`+mint` instructions, all covered by exact keys.

Rail runs all 24 bill agents plus Notes. Six app vase mugs change. The
other 19 requests account for 181,578 `+mint` instructions combined.
The Groups edit runs Groups alone. Search edits and controls run Chat,
Channels, Search and Notes. [Measurements](results.json) include Ford
lookups, hits, vase mugs and actual work per request. A request can
include both skipped imports and fresh work, so the denominator includes
all executed `+mint` instructions, even on unchanged outputs.

## How a comment changes a branch

Compile `lib/search.hoon` alone, then insert `::` and a newline at the
top. With Ford warm, 100% of the work has a candidate and only 1.24%
matches the trace. With separate cold builds the match rises to 16.97%,
including unchanged imports. Repeating the unedited cold build matches
all 32,486,987 recorded observations byte for byte.

The first cold difference is a `+gas` product at observation 5,187,488
(counting from zero). Masking `%dbug` locations and constant `%spot`
hints in jet products moves the first difference to **`+fork` at
5,418,817**. Its three members have byte-identical jam encodings after
masking, but their tree order changes from A B C to B C A.

| Member | Original mug | Shifted mug | Masked mug |
|---|---|---|---|
| A | 1817c463 | 645e035e | 0a349905 |
| B | 46d2fe14 | 46d2fe14 | 46d2fe14 |
| C | 2d6a6dbf | 2d6a6dbf | 2d6a6dbf |

[`+fork`](../../pkg/noun/jets/f/fork.c) constructs a set.
[`+gor`](../../pkg/noun/jets/c/gor.c) orders members by mug and
[`+mor`](../../pkg/noun/jets/c/mor.c) uses the mug of the mug for tree
priority. Source positions participate in both. Further differences
appear in `+fork`, `+rest` and `+tap`. Nock 5 changes from 1 to 0 at
5,555,498 and Nock 6 takes the other branch one observation later.

Masking positions in jet products raises coverage to 23.06% on the
cold library and just 0.92% across the four warm apps. In that latter
test, ignoring nested `+mint` calls raises it to 93.80%. Ignoring only
the memoized `nest` checks raises it to 1.06%. The nested work matters.

Across the four real edits, omitting all jet products gives a median
36.44% match, ranging from 7.05% to 69.46%. That drops observations
the compiler can depend on. A better follow-up is to test whether
Hoon can keep source positions out of type ordering while preserving
error locations and emitted hints. The fork example identifies one
mechanism. Its share of total misses is still unknown.

## What the probe measures

* Use Clay `%ca` scries on one disposable road per pair. Clear the
  temporary memo table at the revision boundary and retain Ford's cache.
  The pair excludes Gall activation and migrations.
* Record Nock 3, 5 and 6 results, mugs of increment inputs and dynamic
  Nock 2 formulas, and successful jet products at dispatch. A pair of
  64-bit accumulators combines nested traces at memo boundaries. On a
  hit, the same child digest comes from a side table indexed by cache
  kind and key, head and tail mugs. All measured runs report zero
  unresolved hits inside active `+mint` calls.
* Match against any old call, including memo hits. Sort new calls by
  entry number and skip descendants of each match. New hits contribute
  zero instructions. Dropping vet from the candidate key gives the
  same trace coverage throughout. Exact keys and observed traces can
  disagree, so the extra coverage uses the union of their intervals.
* Call times use a monotonic clock. Request times use process CPU.
  Runs are single samples on pinned i7-12700K cores with concurrent
  activity. The traced and counter-only comment trials agree on all
  eight vase mugs and instruction counts. Tracing raises CPU for the
  second revision from 25.72 to 31.84 seconds in this pair.
* This is an offline estimate. The probe observes compiled execution,
  uses 31-bit mugs, recognizes spots syntactically and includes memo
  boundaries in the digest. Trace equality cannot justify returning
  an old noun. Some matching calls have different product mugs. A
  working cache would need validation and reconstruction of copied
  output. The branch leaves the production runtime unchanged.

## Reproduce

Follow the [Groups setup](../squash/groups.md#reproduce) for the
assembled desk, uninstrumented Vere, and fresh `arm` fake zod. The
kernel uses Arvo `e1503d28f5` with `+squash-pure`. Use Linux x86-64,
32-bit nouns, Zig 0.15.2, Bash and Python with NumPy. Start with a
clean runtime checkout and a new output directory outside the repo.
The raw trials and ship copies need several GiB. Use a disposable fake
ship only.

```bash
set -euo pipefail
export LC_ALL=C
mkdir "$out/deps"
comm -23 <(cd "$desk"; find -L . -type f | sort) \
         <(cd "$out/src/desk"; find -L . -type f | sort) |
  rsync -aL --files-from=- "$desk/" "$out/deps/"
python3 -B tests/lemmas/stage.py "$vere" "$out/arm/fresh" "$TLON" \
  "$out/deps" "$out/staged"

git apply tests/ford/probe.patch
git apply tests/lemmas/probe.patch
cp tests/lemmas/driver.h pkg/vere/ford-bench.h
cp tests/lemmas/trace.h pkg/noun/lemma.h
cp tests/lemmas/trace.inc pkg/noun/lemma.inc
cp tests/lemmas/members.inc pkg/noun/
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/probe"
git apply -R tests/lemmas/probe.patch
git apply -R tests/ford/probe.patch
unlink pkg/vere/ford-bench.h
unlink pkg/noun/lemma.h
unlink pkg/noun/lemma.inc
unlink pkg/noun/members.inc

bash tests/lemmas/trials.sh "$out/probe/x86_64-linux-musl/urbit" \
  "$out/staged/history/zod" "$desk" "$out/trials" 4
```

The last argument selects a CPU. Staging also uses CPU 4.
The source-change runs use Clay revisions 2–6 on a ship staged through
7. The controls use a ship staged through 9. The script uses the latter
for every pair. Small differences in Ford hits and request totals are
possible across separately staged ships. The detail logs contain actual
observations inside active calls. Only the per-call hashes expand memo
hits via their saved digests.
