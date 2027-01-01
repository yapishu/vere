# Packed 30 with full LTO on Linux

Packed 30 takes 61.42 s against 61.55 s for Warm across four code
placements (−0.21%). This falls within the 1% replay budget. Two
Groups updates take 12.4% less time on average. The replay difference
is too small to call a speedup. [Individual measurements](lto.json)
include worker CPU time, peak RSS and layout checks.

## Replay

Each round runs all four placements of both versions concurrently.
The versions exchange cores in the next round, then move to the next
pair of cores. Across eight rounds, each of the eight binaries runs
once on each of the eight physical P cores. All 64 timed replays and
the 12 plain controls pass mug checks for events 95,002 through 111,385.

| Padding | Warm s | Packed 30 s | Change |
|---|---:|---:|---:|
| 0 B | 61.59 | 61.54 | −0.09% |
| 16 B | 61.56 | 61.45 | −0.18% |
| 32 B | 61.57 | 61.32 | −0.42% |
| 48 B | 61.46 | 61.36 | −0.16% |
| Mean | 61.55 | 61.42 | −0.21% |

Percentages compare mean wall times. Mean CPU times are 61.50 s
for Warm and 61.38 s for Packed 30 (−0.20%). Giving each round
equal weight by averaging the eight within-round changes gives −0.21%.

Across the four pairs of rounds, the changes are −0.16%, +0.05%,
−0.52% and −0.22%. The mean is −0.21%. A rough 95% interval
from those four observations runs from −0.59% to +0.16%
(Student t with 3 degrees of freedom). This assumes independent pairs
of rounds on a shared machine. It measures repeatability for these builds
and excludes uncertainty about other layouts, logs and hardware.

## Plain controls

The two binaries without the padding patch run six times each on
swapped cores. Packed 30 averages 62.50 s against 63.82 s (−2.08%).
The [builds without LTO](README.md#plain-builds) give a 2.87% slowdown.
The plain result changes direction with the build configuration.
The padding average is the decision metric. With LTO the fastest and
slowest padded means differ by only 0.22% on Warm and 0.36% on Packed
30. This test changes both build flags and scheduling relative to the
non-LTO experiment. It cannot isolate the effect of LTO alone.

## Groups updates

Two pairs use the plain binaries and the [same Groups fixture](../stacked.md#verification-and-reproduction).
Each run starts from a copy of one stopped fake zod with unmodified
Arvo `e1503d28f5` and Hoon 135. The 734-file desk is tlon-apps
`4cbb7afe2a` with its pinned dependencies. All four mounted desks
match the manifest. All four ships start 25 agents and pass the init
scry. The timer includes the local Clay commit and activation.

| Pair | Warm s | Packed 30 s | Time saved | Peak worker MiB, warm / packed |
|---|---:|---:|---:|---:|
| CPUs 12 / 14 | 215.89 | 188.40 | 12.7% | 425.7 / 425.1 |
| CPUs 14 / 12 | 202.21 | 177.88 | 12.0% | 426.6 / 425.0 |
| **Mean** | **209.05** | **183.14** | **12.4%** | **426.1 / 425.1** |

The mean saving is 25.91 seconds. Worker CPU time falls by 12.4% too.
The result covers updates on this fixture. The [install result](../stacked.md)
uses a different build. These runs do not measure chat traffic.

## Reproduction

The baseline is [warm hits](https://github.com/yapishu/vere/commit/a4a3079ae9).
[Packed 30](https://github.com/yapishu/vere/commit/c954bd1214) adds one commit.
Both use 32-bit nouns and a 50,000-entry temporary cache. The Linux
x86-64 build uses Zig 0.15.2 with `-Doptimize=ReleaseFast` and
`-Dtarget=x86_64-linux-musl`. All ten link commands specify
`-flto=full`. The commands use the default version and pace settings.
Packaging a release can change the layout. All ten executables from
the reproduction script match the timed binaries byte for byte.

Start on the candidate revision in the Vere checkout. Set `seed` to
a stopped checkpoint through event 95,001. The private log contains
events through 111,385 and beyond. Extract the scripts from the research
branch into scratch space. Leave room for eight copies of the checkpoint.

```bash
out=$(mktemp -d)
git archive research/nock-greedydual tests/greedy/layout tests/admission/replay.py |
  tar -x -C "$out"
dir="$out/tests/greedy/layout"
bash "$dir/build.sh" "$out/build" --lto
cp -r "$seed" "$out/build/seed"
TMPDIR="$out" python3 -B "$dir/run.py" "$out/build" "$out/tests/admission/replay.py" --lto
```

[build.sh](build.sh) applies the measured source diffs in place and
reverses them on exit. [check.py](check.py) verifies the padding and
the 96 opcode table slots. It compares the instructions at each
normalized offset, including local branch targets. Full LTO emits nine
absolute references to `u3j_Dash` and `__stderr_FILE` inside the loop.
The check resolves those exact addresses using the linked symbol table.
It leaves other immediate operands intact.

With zero padding, the linked interpreter is 45,710 bytes on Warm and
46,206 bytes on Packed 30. The layout check confirms that all four
placements have the same instructions and dispatch targets within
each version after accounting for padding and relocated addresses.
Even the zero-byte placement includes a jump at the halt label.
The plain controls omit that jump.

The [driver](../../admission/replay.py) times playback between the event
range announcement and completion of event 111,385, with mug checks on
and `--loom 32`. It excludes startup and the final save. The machine
is a shared i7-12700K. Other jobs, including verification builds on
efficiency cores, can affect elapsed times. Each timed pair shares the
same round and always runs on separate physical cores. The plain builds
swap across cores 0 through 10 in steps of two. The eight-way rounds
begin after Groups completes. Change the CPU list and event bounds
in [run.py](run.py) for a different machine or checkpoint.
