# Reusing block sets in +squash:musk

Use [squash-pure-arm.patch](squash-pure-arm.patch) for source builds.
The [integration tests](integration.md) cover boot, upgrade, replay,
resolver effects, upstream tests and reuse across roots. The benefit
depends on the desks installed. The standard brass boot shows little
difference.

The [Groups benchmark](groups.md) measures the current Tlon desk on
running fake ships. Across two performance-core pairs, the separate
arm cuts mean first-install time by 42.7% and mean time to update the
bundled desk by 47.5%. All 25 agents start in every timed run.

## Isolated body experiment

[shared-probe.patch](shared-probe.patch) reduces median wall time on
one frozen event-16 desk rebuild from 271.88 s to 177.80 s (34.6%).
The experiment swaps one compiled arm body in a copy of the replay.
The separate-arm candidate changes the shape of `musk` and requires a
source build. The isolated timing applies only to the shared probe.

## Why this can save a minute and a half

The partial interpreter uses a stencil to say which parts of a noun
are available. `+squash` collects every block that prevents completion.
`+abet` turns the set into a wait list and `+require` can propagate the set.
A `%full` leaf already holds a set. A `%half` node needs the union of
both children. A `%lazy` leaf can run a resolver to find the answer.

The same subtree can occur many times. A [separate call profile](https://github.com/yapishu/vere/blob/research/nock-repeat-profile/tests/repeat-profile.md)
counts 681,131,033 squash calls, including 664,875,190 exact repeats,
in this event. Recomputation under repeated squash calls accounts for
43.10% of all VM instructions. That figure excludes native execution time.

The shared probe returns a unit. A successful probe carries the entire
set, including a possible empty set. A failed probe says a resolver
is needed. It never executes a resolver itself.

1. Reuse the same probe gate for the whole walk. Memoize its `%half`
   decisions with `~+`. A pair of successful children yields the
   ordinary set union. Encountering a lazy leaf returns failure.
2. On success, use the complete set. On failure, use the original
   recursive union. Each child can still benefit from the probe, and
   each lazy occurrence goes through `+complete` as usual.

This keeps the gate's sample and product types intact. It needs no new
Vere feature, jet or persisted field. A cache miss can add a second
walk and retains nouns for memo keys. The gate context can include the
root. This prevents reuse across different roots. The separate
`+squash-pure:musk` arm keeps the same probe logic under a stable core
context. Both leave resolution to the ordinary walk.

## Measurements

| Arm | Three wall times (s) | Median (s) | Wall reduction vs stock | Median CPU (s) | Median peak RSS (KiB) |
|---|---|---:|---:|---:|---:|
| Stock Vere | 270.33, 274.03, 271.88 | 271.88 | — | 271.86 | 359,036 |
| Original arm through harness (`base`) | 324.83, 284.25, 288.95 | 288.95 | −6.3% | 283.71 | 362,372 |
| [First nonempty set](early-exit.patch) (`first`) | 186.01, 183.75, 175.85 | 183.75 | 32.4% | 183.08 | 362,496 |
| [Probe per node](memo-pure.patch) (`pure`) | 174.80, 180.24, 185.59 | 180.24 | 33.7% | 180.22 | 362,552 |
| [Shared probe](shared-probe.patch) (`shared`) | 183.86, 177.66, 177.80 | 177.80 | 34.6% | 177.78 | 362,544 |

[Individual measurements](results.json) include unsmoothed wall,
user CPU, system CPU and maximum RSS. Runs use separate disposable
copies and CPU affinity on an i7-12700K. Some overlap on the same host.
The 324.83 s control shares its CPU with another compile and uses
278.53 s of CPU. It stays in the table. The four `ref-` samples run
concurrently on separate physical cores. With the same harness the
shared probe uses 37.3% less median CPU than the original arm. Its
peak RSS is 3,508 KiB above stock and 172 KiB above the harness control.

The optimized ranges overlap. Of the isolated variants, the shared probe
preserves the tested effects and handles deep trees well. The [C fold](https://github.com/yapishu/vere/blob/research/nock-sideways-fold/tests/sideways-fold.md)
clocks 184.00 s on this fixture in a separate series. The Hoon change
captures a similar gain without a runtime specialization.

## Correctness checks

The [upstream source](https://github.com/urbit/urbit/blob/e1503d28f5d9d0d5622d74eeb96d19e5c1b2ea56/pkg/arvo/sys/hoon.hoon#L7205-L7215)
has SHA-256 `68f2a1cc76bfbf58ef8c513081cc114aaadd601c1c0d01ef04c7065e3e0057b3`.
The exact three-line patch in `squash/squash-early-exit.patch` produces
`7fcbf16fddea7af0704fde58977b55db126aa0b53887f9f598801c6db30c4089`.
It visits the left child first and immediately returns a nonempty set.

The common block constructors in `+complete` and `+bran` produce
either the empty set or `[~ ~ ~]`. That explains why the shortcut can
succeed in this workload. The type permits arbitrary paths and the
`%core` case of `+bran` accepts a supplied seminoun. Even if all sets
are canonical, the shortcut can suppress a resolver.

| Direct calls in stock eval | Original | First nonempty | Both probes |
|---|---|---|---|
| Distinct full leaves with /one and /two | Both | Only /one | Both |
| Two canonical blocked leaves | Singleton | Singleton | Singleton |
| Empty left, logging lazy right | 1 log | 1 log | 1 log |
| Canonical blocked left, logging lazy right | 1 log | 0 logs | 1 log |
| Canonical blocked left, crashing lazy right | Logs and exits | Returns singleton | Logs and exits |
| Shared mixed tree with two resolvers | 3 logs | 1 log | 3 logs |
| 256 occurrences of the same empty-producing lazy leaf | 256 logs | 256 logs | 256 logs |

The probes match stdout and stderr on the direct cases. A long left
chain with a single lazy leaf at the bottom exposes repeated scans
when each parent builds a fresh probe. At depth 1,024 the original,
first, per-node and shared versions take 0.307, 0.311, 0.580 and
0.319 s respectively, including process startup. A second check gives
0.297, 0.295, 0.543 and 0.297 s. These are stress checks.

Additional exploratory controls in the JSON help explain the choice.
Memoizing the whole gate (`memo`, 172.80 s) or the whole half arm
(`half`, 172.56 s) reduces 256 logs to one or two. Collapsing equal
siblings (`equal`, 287.85 s) also drops logs. Inlining full leaves
(`leaf`, 294.82 s) and probing only at the root with a plain recursive
walk on failure (`guard`, 301.32 and 301.71 s) show no gain.

All four versions of the full Hoon source mint successfully. A separate
check compiles identical unmodified inputs under all four arm bodies.
The complete `eval -j` output matches byte for byte for both
`sys/hoon.hoon` and `lib/math.hoon`. The comparison uses regular files
because piping multi-megabyte output can lose chunks even on stock.
Every replay sample gives the same stock `cram` jam at event 16,
SHA-256 `ff875249d4d155c3aea0881767c056f119c1fc9ce440af1bba69646759361645`.
Matching a final state alone cannot detect missing effects.

## Reproduce

Use Vere develop `b1a32152f3b718c5e1d4c5d50304fc2e132e83fd`,
Zig 0.15.2, x86_64-linux-musl, 32-bit nouns and the urbit/urbit
revision above. Set `URBIT` to a checkout containing that git object.
The preparation script reads it with `git show`. It compiles each
arm in the original `musk` context with `slap`, checks both source
hashes and verifies the original battery against `-:squash:musk`.
The direct checks need only stock Vere.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/stock"
stock="$out/stock/x86_64-linux-musl/urbit"
python3 -B tests/squash/prepare.py "$stock" "$URBIT" "$out/inputs"
```

### Test harness for disposable copies only

The log fixes the kernel and the checkpoint already has cached code.
Editing a source file alone cannot change replay. [replay.patch](replay.patch)
clears caches with `u3m_reclaim()` when requested and changes bytecode
compilation for a structurally verified match of the original battery.
The mug is a prefilter. The logged kernel, subject and event stay fixed.
This isolates the body change and leaves the original battery identity
in the live core. It cannot measure changes to the rest of a freshly
built kernel. Never run this binary against a live or valuable pier.

```sh
git apply --check tests/squash/replay.patch
(
  set -e
  git apply tests/squash/replay.patch
  trap 'git apply -R tests/squash/replay.patch' EXIT
  zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_SQUASH_TEST \
    -Dcopt="-I$out/inputs" -p "$out/probe"
)
probe="$out/probe/x86_64-linux-musl/urbit"
python3 -B tests/squash/compare.py "$stock" "$probe" "$URBIT"
```

The external fixture is a frozen 143-event fake ~zod log with
`.urb/log/0i0/data.mdb` SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.
Point `FIXTURE` to that pier and `CPU` to an available core. Repeat with
fresh destinations for multiple samples. Require the activation line
for every substituted arm and check the replay log for any divergence.

```sh
set -e
cp -a "$FIXTURE" "$out/e15"
"$stock" play -y -f -n 15 "$out/e15"
for mode in stock base first pure shared
do
  pier="$out/pier-$mode"
  cp -a "$out/e15" "$pier"
  bin="$probe"
  if [ "$mode" = stock ]; then bin="$stock"; fi
  U3_SQUASH="$mode" U3_FRESH=1 taskset -c "$CPU" \
    /usr/bin/time -f 'wall %e cpu %U sys %S rss %M' \
    "$bin" play -y -n 16 "$pier" > "$out/$mode.log" 2>&1
  grep 'playback complete' "$out/$mode.log"
  if [ "$mode" != stock ]; then grep "squash: compiling $mode " "$out/$mode.log"; fi
  tail -1 "$out/$mode.log"
  "$stock" cram --yolo "$pier"
  cmp "$out/pier-stock/.urb/roc/16.jam" "$pier/.urb/roc/16.jam"
done
```
