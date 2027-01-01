# Does stable fork traversal help +mint?

**Keep the existing traversal.** Sorting fork members inside `+nest`
avoids the [first branch change caused by a comment](../lemmas/README.md#how-a-comment-changes-a-branch).
The next difference is another set inside `+nest`. The Hoon sort costs
more than the potential reuse and also changes some error messages.

## Groups rebuilds

Each run starts at `tlon-apps` revision `50b6230d8b32`, adds a comment
at the top of `lib/search.hoon`, then changes the snippet lead from 64
to 63. Each revision requests Chat, Channels, Search and Notes in that
order. Ford keeps its cache between revisions. The [baseline](../squash/groups.md)
uses Arvo `e1503d28f5` with `+squash-pure`. Both kernels complete a source
upgrade, a brass pill build, a fresh fake boot and eight Clay commits.

| Warm rebuild | Baseline ops | Hoon ops | Baseline CPU | Hoon CPU | Baseline trace | Hoon trace |
|---|---:|---:|---:|---:|---:|---:|
| Comment | 4.12B | 6.25B | 24.30 s | 32.79 s | 0.68% | 0.46% |
| Literal | 3.80B | 6.17B | 22.83 s | 31.30 s | 0.90% | 0.56% |

Ops count all dispatched bytecodes. CPU covers the four compilation
requests with only the dispatch counter active, one paired run on
separate i7-12700K performance cores. Chat alone accounts for 2.01B of
the extra 2.13B instructions on the comment edit. On the library by
itself, median CPU over three runs goes from 478 to 484 ms for the
comment and 478 to 483 ms for the literal. The tests exclude Gall
activation and migrations.

Trace coverage is the share of actual `+mint` instructions inside
outermost calls matching the preceding revision's candidate key and
decision digest. See the [trace method](../lemmas/README.md#what-the-probe-measures)
and [results](results.json). These are estimates from separate traced
runs. Within each kernel, all vase mugs and instruction counts match
the counter-only runs. No result cache is active
beyond Vere's ordinary memoization.

## Isolating the order change

[`nest.patch`](nest.patch) sorts temporary lists at the two fork
traversals in `+nest`. It compares the first differing part of the
members, skipping paired `%dbug` positions and constant `%spot` hints.
Raw `+dor` breaks ties. The stored set, its membership operations,
and the members passed to the compiler keep their original contents.
This only addresses the traversal at those two sites. Nested sets can
still have different shapes.

The [offline C model](order.inc) applies that comparison directly to
a tap of the active nest operands. This holds the compiler battery
fixed and removes the Hoon sort's own observations. It changes 1,399
of 2,035 traversals on the warm library comment edit. All 15 jammed
vases match the baseline byte for byte across three library and twelve
app requests. This check concerns the model. The separately booted Hoon
kernels embed different compiler code in their vases.

| Comment edit, warm library | Baseline | C model | Hoon |
|---|---:|---:|---:|
| Full decision trace | 1.24% | 1.24% | 1.23% |
| Mask source locations in jet products | 6.15% | 6.15% | 5.92% |
| Also ignore fork tree shape | 6.52% | 6.52% | 6.07% |
| Also ignore tree shape of set insertion results | 6.96% | 7.35% | — |

These progressively looser comparisons affect only the observer.
Masking uses syntactic patterns and a commutative sum of mixed member
mugs. Neither is a sound key for returning a cached result.

In separate cold library builds, the first different Nock decision
moves from observation 5,555,498 to 5,812,175 in the model. With
locations and fork shape masked, the first different jet result is
now a set insertion at 5,555,585, inside `+nest`. The two members
have byte-identical jam encodings after masking, in reverse tree
order. Ignoring insertion order exposes a difference in `+gas` at
5,751,503. The full four-app trace in the model still covers just
0.72% on the comment and 0.89% on the literal.

## A diagnostic counterexample

```hoon
!:
|=  a=?(%foo %bar %baz)
^-  ?(%qux %zap)
a
```

The baseline reports `-have.%bar`. The new traversal reports
`-have.%foo`. Both point at line 4, and both move to line 5 after
inserting a comment. The order matters because `+levy` can stop
at the first failing member.

[`guard.patch`](guard.patch) keeps the original `+levy` order when
`tel` requests a diagnostic. Its complete jammed result matches the
baseline for two successes and six failures, including the shifted
copies. See the [diagnostic output](diagnostics.json). Only the unguarded change
has full boot and Groups measurements.

## Reproduce

Use the [lemma setup](../lemmas/README.md#reproduce) through staging
the baseline, including the same 26 pinned desk dependencies.
Use Linux x86-64, Zig 0.15.2 and a clean runtime checkout. Run from
the Vere root with absolute paths and stopped disposable fake ships.
Allow around 15 GiB for the exported sources, piers and traces.

```bash
set -euo pipefail
src="$out/ordered"
python3 -B - "$URBIT" "$src" <<'PY'
from pathlib import Path
import sys
sys.path.insert(0, "tests/squash")
from boot import prepare
prepare(Path(sys.argv[1]), Path(sys.argv[2]), "arm", False)
PY
patch --no-backup-if-mismatch --fuzz=0 "$src/pkg/arvo/sys/hoon.hoon" tests/type-order/nest.patch
"$vere" -F zod -B "$URBIT/bin/brass.pill" -l -x -t --no-dock \
  -A "$src/pkg/arvo" -c "$src/pier"
python3 -B tests/squash/groups.py "$vere" "$src/pier" "$desk" "$src/prep" 8 prepare
"$vere" -F zod -B "$src/prep/zod/.urb/put/brass.pill" -l -x -t --no-dock -c "$src/fresh"
python3 -B tests/lemmas/stage.py "$vere" "$src/fresh" "$TLON" "$out/deps" "$src/staged"
python3 -B tests/type-order/diagnostics.py "$vere" "$out/arm/pkg/arvo/sys/hoon.hoon" "$out/diagnostics"
bash tests/type-order/build.sh "$out/order-probe"
bash tests/type-order/trials.sh "$out/order-probe/x86_64-linux-musl/urbit" \
  "$out/staged/history/zod" "$src/staged/history/zod" "$out/order-trials" 4
```

The final argument selects a CPU for sequential reproduction. The
recorded trials overlap on separate pinned cores. The offline probe
uses the existing Ford driver and keeps all changes under tests.
