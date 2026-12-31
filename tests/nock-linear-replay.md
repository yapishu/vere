# Linear fingerprints for local replay

On a fake ~zod replay, keeping only a fingerprint between events works
well for 102 of 127 updates. The other 25 cause enough rearrangement
to make repeated full walks expensive. Combining the difference walk
with a small sparse column brings median replay time to **7.80 seconds**
and peak memory to **10.3 MiB above stock**.

Use this probe only to compare trusted local experiments. Different
nouns can deliberately produce identical values for every choice of
these two matrices. A mismatch flags a discrepancy. Agreement does
not establish equality. Never use the value for consensus, signatures,
deduplication or validation of external inputs. Normal replay mug
checks remain in place. The opt-in build flag is `U3_LINEAR_REPLAY`.

## Results

Each trial starts from a fresh copy of the same event-16 checkpoint
and plays through event 143. Stock is develop b1a32152f3. Dense is the
incremental SHA-256 experiment at 000fe4022f. The last two rows use
this branch, once with default settings and once with `U3_LINEAR_CUT=1024`.

| Build | Wall seconds over three trials | Median CPU seconds | Median peak RSS, KiB | Extra MiB |
|---|---|---:|---:|---:|
| Stock | 6.79, 6.56, 6.30 | 6.55 | 1,028,104 | 0 |
| Dense SHA-256 | 10.68, 10.74, 11.77 | 10.73 | 1,481,592 | 442.9 |
| Linear, no retained cell values | 28.69, 29.03, 28.07 | 28.67 | 1,078,812 | 49.5 |
| Linear, sparse fallback | 8.44, 7.80, 7.61 | 7.80 | 1,038,628 | 10.3 |

The sparse fallback cuts median elapsed time by 27% against dense
SHA-256. The two probes compute different quantities with different
assurance. Stock remains fastest. For the same SHA-256 encoding, see
[the sparse SHA-256 experiment](https://github.com/yapishu/vere/blob/research/nock-sparse-columns/tests/nock-state-digests.md).

Zig 0.15.2, x86-64 Linux musl, ReleaseFast without LTO, 32-bit nouns,
i7-12700K. Runs alternate order on CPU 12. Other validation and build
jobs use separate cores. CPU time combines user and system time. RSS
is the process peak, which includes temporary allocations and can occur
at different points in a run. The epoch file `.urb/log/0i0/data.mdb`
has SHA-256
`f617355f37973ddde851c2fb116b43e243d7ed1708b6862c87e2a82bf5ef332a`.
The fixture is external. These figures describe one startup workload.

### Why the fallback matters

The successful differences visit a median of 153 unequal pairs in
about 14 microseconds. A 4,096-pair limit bounds speculative work.
Even a 4,000,000-pair screen encounters the same 25 fallbacks. Moving
a shared subtree to a new axis changes its coefficient. Pointer sharing
alone cannot cancel such a move.

| Work across 128 roots | No retained cell values | Sparse fallback |
|---|---:|---:|
| Initial and fallback visits | 432,600,754 | 18,752,118 |
| Writes to the persistent column | 0 | 8,038 |
| Hits on that column | 0 | 4,104 |
| Median total time in walks | 21.796 s | 1.203 s |

The final fallback occurs at 72. Starting with the saved fingerprint
for that checkpoint, all 71 remaining updates use the difference
walk. They take 1.66 ms of total walk time in the median run. Three
trials on CPU 10 give median end-to-end times of 0.35 s stock, 0.36 s
linear and 4.54 s dense SHA-256. Dense must populate its cache at
startup. This suffix is selected because it is stable. It cannot
predict how often a live ship will encounter rearrangements.

## Implementation

In `_mars_poke_play`, the successful result and the old kernel root
are both live after the normal mug check and before `u3z(u3A->roc)`.
The walker takes no references and completes before release. Failed
events do not advance the fingerprint. The experiment applies to
offline playback only.

The two coordinates use arithmetic modulo 2^61 − 1. The fixed matrices
and vector reproduce the ten draws from Python's
`random.Random(2026).randrange((1 << 61) - 1)`, in row-major order for
the two matrices, followed by the vector. Atom encoding follows
`linhash.py` in the supplied experiment archive. It uses BLAKE2b-128
with the public key bytes `ship` on minimal little-endian bytes. The
little-endian integer result scales the vector. The cell rule is

```text
F([a b]) = L F(a) + R F(b)
F(new)   = F(old) + delta(old, new)
```

The iterative difference walk returns zero immediately for identical
noun handles. It combines the two child differences by the same cell
rule. When a cell replaces an atom, it subtracts the atom at that axis
and treats absent children as the zero vector. The reverse edit adds
the new atom. Absence differs from the Nock atom zero. Large difference
walks use a temporary table of exact noun pairs. Exceeding the budget
discards the partial result and starts a full walk of the new root.

A full walk temporarily memoizes multiply referenced cells, including
pending gains, and keeps a fixed-size atom table. Both are freed after
the walk. This avoids repeatedly expanding a shared graph. The default
retains no per-cell values across events. A positive cut adds a
65,536-slot direct-mapped table in memory. During full walks only, store
a result when the number of newly evaluated, uncovered cells reaches
the cut. A store or a hit resets that count. Only an exact live noun
handle can hit. Home-road release invalidates the slot. Sweep, ream,
compaction and replay completion clear the column.

## Verification and reproduction

All six measured linear runs agree at every root with a separate
replay that computes all 128 fingerprints from scratch. Each resume
agrees on its 71 events. The full and differential traversals share
the atom and cell arithmetic. The Nock test checks independent Python
vectors, sharing, both kinds of shape change, the budget and release.
Nock, jets and soft tests pass with 32-bit and 64-bit nouns.

Using stock `cram --yolo`, trial one in each mode and the resumed
replay produce byte-identical event-143 rocks compared with stock.
The rock SHA-256 is
`e24577229d5aa9e2fd526c763af0c68d40f4e880593c83620325d61e383631f4`.

Use disposable copies of a trusted checkpoint. The playback helper
saves one record in `.urb/chk/linear-replay.v1` after the requested
final checkpoint succeeds. It automatically supplies that record to
the next invocation. Event number, format, coordinate range and root
mug catch accidental mismatches. The record must itself be trusted.
It sits outside Vere's image and is ignored by stock builds.

```sh
out=$(mktemp -d)
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_LINEAR_REPLAY -p "$out"
bin="$out/x86_64-linux-musl/urbit"
for tag in ref zero hybrid resume
do
  cp -a "$seed16" "$out/$tag"
done
U3_LINEAR_LIMIT=0 "$bin" play -y -n 143 "$out/ref" >"$out/ref.log" 2>&1
"$bin" play -y -n 143 "$out/zero" >"$out/zero.log" 2>&1
U3_LINEAR_CUT=1024 "$bin" play -y -n 143 "$out/hybrid" >"$out/hybrid.log" 2>&1
python3 tests/play-linear.py "$bin" "$out/resume" 72 >"$out/first.log" 2>&1
python3 tests/play-linear.py "$bin" "$out/resume" 143 >"$out/last.log" 2>&1
python3 tests/check-linear-replay.py "$out/ref.log" "$out/zero.log" "$out/hybrid.log" "$out/last.log"
zig build nock-test jets-test soft-test -Doptimize=ReleaseFast -Dno-lto=true -Dcopt=-DU3_LINEAR_REPLAY
```

For an in-process cross-check, set `U3_LINEAR_VERIFY=0/1`. A fraction
such as `1/4` checks event numbers congruent to 1 modulo 4. For a fresh
reference leave `U3_LINEAR_START` and `U3_LINEAR_CUT` unset and use
`U3_LINEAR_LIMIT=0`.
