# Reusing a compiled Hoon prefix across edits

Compiling 32 variants that use the same CSV library takes **84.4% less
CPU** in this experiment. The benefit depends on retaining the parsed
library and compiling several different expressions against it within
one evaluation. A cold Clay desk rebuild has a different access pattern.

## What the cache reuses

Hoon's [`++mint`](https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L9967-L10145)
compiles `=>  a  b` (the `%tsgr` node) in two stages. It compiles
`a` with goal `%noun`, then uses the resulting type as the subject type
for compiling `b`. Both the inferred type and the Nock formula for
`a` can survive an edit to `b`.

The ordinary whole-call memo lookup runs first. On an eligible miss
Vere replaces the sample of the compiler gate with `[%noun a]` and
uses that **entire gate** as the prefix key. This preserves the compiler
code, type environment, vet flag and recursion guards. Matching requires
noun equality. A miss runs the existing Hoon compiler on `a`. Vere
passes its result back in a `%hand` node in place of `a`, so Hoon
checks the new suffix against the original goal and combines the
formulas. Simple slots, wings and literals bypass the split.

A road is a temporary allocation arena. The local transient memo table
holds the prefix. When both syntax and subject type come from an older
road, a successful virtual call can return one candidate together with
its product. The parent retains the candidate for the next sibling.
Only an inner parent receives it. A failed child exports nothing.
Neither the home road nor the persistent memo tables store these entries.

This is opt-in. The probe skips virtual calls with scry access, portable
memo harvesting, tracing and selected debug modes. Observed scries,
logging, profiling hints and general hint callbacks suppress insertion
during compilation. This is a partial effect check. It still needs an
audit of native jet effects, registration and the compiler contracts on
other kernels. Large retained types can keep substantial graphs live.
The extra call and cache work cost time when the prefix keeps changing.

## Edit benchmarks

Each process parses one source file, then runs 32 compiler calls. Each
call selects the same library arm and pairs it with a different literal.
Each uses a fresh child via `~(mule vi |)`, except the local case which
stays on one road. The files are unmodified sources from
[urbit/pkg/arvo/lib](https://github.com/urbit/urbit/tree/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/lib).
The edit sequence is generated. It measures the compiler directly and
includes process startup and parsing.

| Prefix | Stock CPU, s | Reuse CPU, s | Paired CPU change |
|---|---:|---:|---:|
| csv, selecting parse | 2.484 | 0.386 | −84.4% |
| number-to-words, selecting eng-us | 1.519 | 0.379 | −75.0% |
| bits, selecting and | 0.308 | 0.309 | +0.01% |
| list, selecting append | 0.325 | 0.326 | −2.7% |
| 120 additions, sibling roads | 0.588 | 0.341 | −42.3% |
| 120 additions, same road | 0.561 | 0.328 | −41.6% |
| 120 additions, prefix also changes | 0.571 | 0.579 | +1.6% |

[Samples](mint-reuse.jsonl) contain pairs of [CPU seconds, wall seconds].
Times are medians over six pairs after a warm-up pair. Changes are
medians of within-pair ratios. Order alternates. Small differences on
the short runs are noisy. The control is Vere
`b1a32152f3b718c5e1d4c5d50304fc2e132e83fd`. Both binaries use Zig 0.15.2,
32-bit nouns, ReleaseFast, LTO and x86-64 Linux musl. Processes run on
CPU 14 of a shared i7-12700K.

## Replay and limits

An instrumented stock rebuild of event 16 records 464,763 mint calls.
Of 230,579 misses, 7,123 repeat a previously seen tuple of input mugs.
Their non-overlapping time is about 0.35 s. This is an opportunity
estimate only. Mugs can collide, and nested calls can still be pending.
The existing memo key already captures most of the whole-call reuse.

The prefix cache gets **zero hits** and three misses in a separate
instrumented event-16 replay. The stock and reuse LTO builds take
247.60 and 248.94 CPU seconds respectively (+0.54%, one pair on
CPU 8). Peak RSS is 362,576 and 363,312 KiB. There is no evidence of
a cold rebuild gain. Broader pilots caching whole gates for type
inference and name lookup exceed the control runtime and stop early.

Use separate disposable copies of the frozen ~zod log (epoch file
`.urb/log/0i0/data.mdb` SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`).
Prepare the shared seed with stock `play -y -f -n 15`, then run
`play -y -n 16` from each copy. Resume each build with `play -y -n 143`.
Both builds pass replay mug checks. Stock `cram --yolo` produces
byte-identical rocks at events 16 and 143. The fixture is external.
These checks cover saved state and leave intermediate effects to be
tested separately.

## Reproduction

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -p "$out/stock"
zig build -Doptimize=ReleaseFast -Dcopt=-DU3_MINT_REUSE -p "$out/reuse"
stock="$out/stock/x86_64-linux-musl/urbit"
reuse="$out/reuse/x86_64-linux-musl/urbit"
taskset -c 14 python3 tests/bench-mint-reuse.py "$stock" "$reuse" \
  --libdir "$URBIT/pkg/arvo/lib"
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_MINT_REUSE \
  -Dcopt=-DU3_MINT_STATS -Dcopt=-DU3_MINT_VERIFY -p "$out/verify"
python3 tests/bench-mint-reuse.py "$stock" "$out/verify/x86_64-linux-musl/urbit" \
  --verify --libdir "$URBIT/pkg/arvo/lib"
zig build nock-test jets-test soft-test -Doptimize=ReleaseFast \
  -Dno-lto=true -Dcopt=-DU3_MINT_REUSE
```

Omit `--libdir` for self-contained cases. Repeat with `-Dvere64=true`
on both binaries for wide nouns. The timed driver compares printed
result mugs and stderr. The verification build additionally runs
the original mint body on the unmodified gate and checks the complete
type and formula for equality. The two evaluations share the road's
other caches. Both widths pass 228 such checks apiece, with 31 hits
per unchanged-prefix batch and zero for the changing control.
Separate cases compare changed subject types, failing prefixes,
failing suffixes and scry-enabled virtualization. Nock, jet and soft
tests pass on both widths.
