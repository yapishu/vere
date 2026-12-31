# Dispatching Hoon tag switches in Vere

A chain of Nock 6 tests on the same slot can use one lookup. The
compiler collects 8–128 consecutive direct-atom cases with a common
axis and guard. It accepts either order of equality operands. A cell
guard checks the parent before reading the tag. Chains stop at a
different test shape, a hint in the test or between cases, or a tag
or axis outside the 31-bit range.

The assembler uses the measured instruction widths to store byte
offsets in an open-addressed table in the program's literal pool.
A duplicate keeps its first target. A miss enters the remaining
formula. A missing axis still bails. The dispatch instruction keeps
the subject on the stack for the selected body.

## Timings

Jump tables save 12.1 seconds on a fresh Groups install with the
squash optimization already active. The four pairs save 10.35%,
4.99%, 10.15% and 7.40%. Mean worker CPU time falls from 145.89 s
to 133.95 s. Mean worker peak RSS is 327.7 MiB vs 327.5 MiB.

| Workload | Baseline | Jump tables | Time saved |
|---|---:|---:|---:|
| Install Groups | 146.80 s | 134.70 s | 8.2% |
| Compile 32 variants of csv | 4.172 s | 3.294 s | 21.1% |
| Compile 32 variants of number-to-words | 2.157 s | 1.908 s | 11.6% |
| Five libraries through Ford | 466 ms | 433 ms | 7.0% |
| One million decrement, mug and XOR steps | 553 ms | 549 ms | 0.6% |

Arithmetic means of four concurrent pairs on separate physical cores
of an i7-12700K. Both binaries use ReleaseFast, 32-bit nouns, Zig
0.15.2 and the same Hoon 135 kernel with the separate squash arm.
The runtime baseline matches develop b1a32152f3. Groups uses performance
cores, with a core swap for the second pair and a different pair for
the fourth. The loops use efficiency cores 16 and 18 with alternating
assignments. Other benchmark and build jobs overlap. The small
difference on the loop without a switch is inconclusive.
[Raw measurements](results.json) include per-run CPU assignments,
Groups worker CPU and memory, and checksums.

### Checks

- All eight fresh installs of tlon-apps 808ab970f9c1 reach 25 live
  agents and pass the Groups init scry. Timings cover local commit
  through activation. Network transfer and client startup are excluded.
- The [offline Ford probe](https://github.com/yapishu/vere/tree/research/nock-ford-fork/tests/ford)
  gives identical jammed vases for the 24 bill agents and five base
  libraries. The library sample reads math, csv, number-to-words, bits
  and list with %ca on one road after clearing caches. The agent
  comparison uses one serial build per interpreter.
- Nock, jet and soft tests pass with 32- and 64-bit nouns. Tests cover
  duplicate tags, both operand orders, guards, invalid lookups, stack
  position, long chains and wide literal indexes.
- The patched live kernel passes 608 unit tests and builds 23 agents,
  202 generators, 91 marks and 84 threads. The live squash checks
  cover both arm identities, resolver logging and failure, and distinct
  block sets. See the [integration procedure](../squash/integration.md).

### Reproduce

Use the [Groups setup](../squash/groups.md) with the arm variant to
prepare an uncached base and Landscape pill. Boot a separate fake
ship with each binary from that same pill so both compile their own
bytecode. Use the Groups install driver with each corresponding
stopped pier. For the standalone loops use fresh copies of the same
piers. The final argument selects a CPU.

```sh
zig build -Doptimize=ReleaseFast -Dno-lto=true -p "$out/jump"
zig build -Doptimize=ReleaseFast -Dno-lto=true nock-test jets-test soft-test
zig build -Doptimize=ReleaseFast -Dno-lto=true -Dvere64=true nock-test jets-test soft-test
python3 -B tests/dispatch/control.py "$vere" "$pier" "$out/arm/pkg/arvo/lib" "$out/control" 16
```

Each control uses %bout around just the loop. The compilation loops
change one literal per iteration, sum the mugs of the results and
require matching checksums. The separate jam comparison covers full
products. Inner loop timings exclude click and ship startup.

This is a research branch. The cutoffs are provisional. More work
includes profiling the table size tradeoff, checking deep nested
switches for stack growth and testing bytecode cache handling across
runtime upgrades and downgrades. Benchmark on copies of disposable piers.
