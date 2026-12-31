# Sizing the addition jet by its top word

The large-atom path of `u3qa_add` knows both input word counts. It
can size its result using only the most significant bit of each
full-length operand. It also knows exactly which words the carry loop
writes. Using these facts removes two bit-length measurements and
a zero fill over the output buffer.

## Why it works

Let B be the word radix and n the larger word count. If neither
operand has bit n·log₂(B)−1 set, both are below Bⁿ/2 and the sum fits
in n words. Otherwise the slab has room for n+1. A shorter operand's
implicit top word is zero. The word count goes through the slab's
checked size conversion.

After emitting i words, the original sum equals the emitted prefix
plus Bⁱ times the sum of the two unread operands and carry. Each
iteration writes one digit and transfers at most one carry. When
one operand ends, the jet propagates any carry and copies the remaining
suffix. All n lower words are written. The bare slab supplies a zero
last word, so the only optional word already has the right value if
the final carry is zero.

[The SMT checks](prove-add.py) use the atom type to interpret the Hoon
`++add` recurrence over naturals. The first argument decreases and the
sum is invariant. The checks also establish the limb step, capacity
bound and output coverage for 32- and 64-bit words. The initial prefix
is zero with scale 1. Induction on the number of emitted words connects
the step to the final result.

The model is hand-written. It assumes canonical valid buffers, successful
allocation, defined carry and copy operations, and the bare slab's
last-word guarantee. The checks cover arithmetic and initialization.
They leave C memory safety, compiled machine code and the translation
from Hoon to Nock outside the proof. The runtime consumes no certificate.

## Measurements

Median CPU nanoseconds per call on an i7-12700K pinned to CPU 4.
Each cell gives stock → branch and median paired change. The benchmark
adds a repeated 0x55 byte pattern to itself or to 1. It includes allocation
and release. These inputs exercise the no-final-carry case. Carry chains
are covered separately by correctness tests. [All ten pairs](add-word-samples.jsonl)
alternate order after one warm-up pair.

| Words | 32-bit equal operands | 32-bit plus one | 64-bit equal operands | 64-bit plus one |
|---:|---:|---:|---:|---:|
| 4 | 21.9 → 18.6 (−15.0%) | 20.5 → 17.7 (−13.9%) | 21.6 → 18.3 (−15.2%) | 20.8 → 17.2 (−16.7%) |
| 32 | 40.9 → 25.3 (−38.3%) | 34.7 → 18.2 (−47.6%) | 39.7 → 25.0 (−37.1%) | 34.3 → 18.4 (−46.4%) |
| 256 | 111.0 → 90.9 (−17.6%) | 43.1 → 25.9 (−39.8%) | 110.0 → 93.4 (−15.5%) | 46.8 → 29.1 (−37.7%) |
| 2,048 | 695.1 → 662.5 (−4.2%) | 97.2 → 58.4 (−40.5%) | 721.9 → 664.7 (−8.0%) | 146.5 → 83.9 (−42.7%) |
| 16,384 | 5,808 → 5,180 (−10.9%) | 1,926 → 1,062 (−44.6%) | 6,665 → 5,214 (−21.9%) | 3,774 → 2,076 (−45.3%) |

The small direct-atom path is unchanged. These results establish a jet
microbenchmark gain. A whole-ship speedup depends on operand sizes
and call frequency.

## Reproduction

Use Zig 0.15.2, x86-64 Linux musl and Python with `z3-solver`. The
control uses the same test harness and `pkg/noun/jets/a/add.c` from
`b1a32152f3b718c5e1d4c5d50304fc2e132e83fd`. Benchmark output lists
word count, operand choice (0 for equal, 1 for one), and nanoseconds.

```sh
python3 tests/prove-add.py
taskset -c 4 zig build jets-test -Dno-lto=true -Doptimize=ReleaseFast -Dcopt=-DU3_ADD_BENCH
zig build jets-test -Dno-lto=true -Doptimize=ReleaseFast -Dcopt=-DU3_MEMORY_DEBUG
```

Repeat both builds with `-Dvere64=true`. The jet tests compare 13,260
sums per width with GMP, including unequal lengths, zero, long runs
of ones, both operand orders and different high bits. Both widths
pass with slab poisoning enabled. Replay of events 17–143 from the
stock ~zod event-16 checkpoint passes mug checks and yields the same
stock-crammed rock as the control (32-bit, SHA-256
`e24577229d5aa9e2fd526c763af0c68d40f4e880593c83620325d61e383631f4`).
