# Reproducing the cache measurements

Run `python3 -B tests/cache-capacity/check.py` to check the published data and print means by configuration. The checks include the per-round CPU rotation, paired wins, phase totals, agent counts, process exits, OOM counts, replay lengths, option forwarding and sampler totals. The private pier, event log, query results and their digests stay local.

## Build

Use a clean checkout of this research branch on x86-64 Linux. The benchmark uses Zig 0.15.2, `ReleaseFast`, `x86_64-linux-musl`, 32-bit nouns and LTO. The build helper uses the checkout revision for its version suffix. The two measured default binaries carry the same `b1a3215` suffix. Each trial checks the limits passed to the worker.

| Name | Runtime sources |
|---|---|
| `stock` | [develop at b1a32152f3](https://github.com/urbit/vere/commit/b1a32152f3b718c5e1d4c5d50304fc2e132e83fd) |
| `default` | [200k temporary default](https://github.com/yapishu/vere/commit/be0a5942643834888f3525d9ed6cc0dbda5aeca8) on that base |
| `warm` | [refresh the warm bit on nested lookups](https://github.com/yapishu/vere/commit/a4a3079ae92873b291fc8045dfd15e18418dc002) on the same base |
| `packed` | [30-call admission](https://github.com/yapishu/vere/commit/c954bd121485f358aa6611cad1de552367131a70) with the warm-bit change |

The disassembly of the interpreter loop matches across the two default builds. A separate rebuild of all seven variants using the commands below reproduces the interpreter disassembly of each benchmark binary.

The [build helper](build.sh) temporarily applies the selected runtime diff in the checkout and reverses it on exit. Run one build at a time. Use a private directory on a machine with ample scratch space.

```bash
set -euo pipefail
umask 077
ulimit -c 0
tools=$PWD/tests/cache-capacity
export CAPACITY_LAB=$(mktemp -d)
lab=$CAPACITY_LAB
fork=https://github.com/yapishu/vere.git
git fetch "$fork" perf/temporary-memo-admission research/nock-groups-reads research/nock-greedydual
bash "$tools/build.sh" runtime
for wide in false true; do
  zig build -Dtarget=x86_64-linux-musl -Doptimize=ReleaseFast -Dvere64="$wide" \
    hashtable-test nock-test equality-test --summary all
done
```

Set `repos` to the parent of Git checkouts named `urbit`, `tlon-apps`, `jars`, `landscape` and `mcp`. The fixture helper checks the contents of each assembled desk against the pinned manifest. Use Python 3.12+, PyYAML, git, tar, rsync, GNU time, patch and Urbit click with click-format.

```bash
fixtures=f5eadc76a96a4fed3338b8a276a07dff1dbd90ed
helper=475d1a6f6c59b7bcec6a531e17cdb4be3b4795e8
git archive "$fixtures" tests/ordered/results.json tests/ordered/install.patch tests/reads/stage.py | tar -x -C "$lab"
mkdir -p "$lab/work/bundle"
git archive "$helper" tests/greedy/desks.py tests/squash/{boot,prepare,groups}.py tests/squash/squash-pure-arm.patch | tar -x -C "$lab/work"
patch -s --fuzz=0 "$lab/work/tests/squash/groups.py" "$lab/tests/ordered/install.patch"
PYTHONPATH="$lab/work/tests/greedy" python3 -B - "$repos" "$lab" <<'PY'
import json
import sys
from pathlib import Path
from desks import DESKS, assemble
repos, lab = map(Path, sys.argv[1:])
expected = json.loads((lab / "tests/ordered/results.json").read_text())["revisions"]
for name in ("groups", "harness", "jars"):
    actual = assemble(repos, lab / "work/bundle", name, *DESKS[name])
    assert actual == expected[name], name
    print(name, actual["files"], actual["sha256"])
PY
helpers=$lab/work/tests/squash
desk=$lab/work/bundle/groups
```

The target is Groups 12.7.0, 734 files from tlon-apps `4cbb7afe2a134071fd8485a0c2d01967e4113a03` plus its desk dependencies. The assembled digest is `1c1bc8d2a72fba006e7128e696b3f25df942beb47592c3fc2d1e24df77fbb9e5`.

## Offline VM comparison

Use two **disposable, stopped, offline copies**. Keep copies of a real ship disconnected from the network. These images contain private state. Keep the lab, the disk backing directory and any logs private. The VM runner only writes to temporary overlays and starts QEMU with `-nic none`. The guest checks that the only interface is loopback.

- `update` points to a test pier with Groups 12.2.0, 24 active agents and the desk mounted as `groups`. The source fixture has a 1,097,433,088-byte checkpoint.
- `install` points to a separate copy with Groups uninstalled and unmounted. The Clay desk and its history remain. Gall reports zero active Groups agents. This measures a **reinstall**. The fresh install in the next section uses a fake ship.

The guest builder targets Ubuntu on x86-64, with a static `/usr/bin/busybox`, system Python, bash, rsync, nc.openbsd, e2fsprogs, util-linux, QEMU, qemu-img and KVM. Supply a Linux kernel with devtmpfs, virtio-blk and ext4 built in. The measurements use `7.0.0-56-generic`. The guest root is read-only. Each data image is 7 GiB sparse and the swap image is 2 GiB sparse. Size the data images for your own fixtures if needed.

For the host-memory series use a private tmpfs for `$lab/vm`. The helper creates that directory. For the disk pairs put `$lab/io` on an SSD supporting direct I/O. The two sets of read-only backing images must have identical contents. The commands assume `$lab` is on tmpfs, and `ssd` is a private scratch directory on the SSD.

```bash
/usr/bin/python3 -B "$tools/guest/images.py" "$kernel" "$update" "$install"
mkdir "$ssd/capacity-disks"
ln -s "$ssd/capacity-disks" "$lab/io"
cp -p --sparse=always "$lab/vm"/{update.ext4,install.ext4,swap.raw} "$lab/io/"
python3 -B "$tools/guest/series.py" matrix 2 6 10
python3 -B "$tools/guest/series.py" headroom 0 4 8
python3 -B "$tools/guest/series.py" disk 16 18
python3 -B "$tools/guest/series.py" disk4 17 19
python3 -B "$tools/guest/mapping.py" 12 14
python3 -B "$tools/guest/series.py" noswap 12 14
python3 -B "$tools/guest/export.py" > "$lab/vm.csv"
```

Each mode runs its paired cases concurrently and starts a fresh one-vCPU guest per trial. Choose distinct physical cores. A completed case is reused on resume, so use a fresh lab if inputs change. A failed case stops the series. The host here is an i7-12700K. Several modes run concurrently on disjoint cores. The mapping check runs separately from the timed comparisons.

| Mode | Guest RAM | Guest swap | Host backing | Comparisons |
|---|---:|---:|---|---|
| matrix | 2 GiB | 2 GiB | tmpfs | Three rotating rounds of 50k, 100k, 200k per build and task |
| headroom | 1.5 GiB | 2 GiB | tmpfs | Same schedule for stock and packed |
| disk | 2 GiB | 2 GiB | NVMe | Four pairs of actual defaults per task |
| disk4 | 4 GiB | 2 GiB | NVMe | Four pairs of actual defaults per task |
| noswap | 2 GiB | 0 | NVMe | Four pairs of defaults with the guest allowed to reserve the loom |

All VM trials use `--loom 31 --sand-zone 4 -t -L --no-dock`. The first two modes pass `-C` explicitly. The disk-backed modes omit `-C` and alternate cores. The disk runs use `cache=none` for the pier and swap drives. The 2 GiB and 4 GiB disk pairs use efficiency cores. The swapless pairs and the two matrices use performance cores. Compare within a row and workload. Absolute times between rows also reflect CPU placement, host load and storage.

[The mapping check](data/mapping.csv) records the 2 GiB guest with Linux's default overcommit policy and no swap. Both processes report `boot: mapping 2048MB failed` before any desk work. The `noswap` test sets `vm.overcommit_memory=1` **inside the disposable guest only** to separate virtual address reservation from physical memory pressure. It measures a distinct configuration. Treat this as a diagnostic only.

### What the measurements cover

- The guest checks the worker's temporary and persistent limits, initial agent count and desk version. It stages the target files with rsync. Wall and worker CPU time start immediately before `kiln-commit`. The timer includes the Clay commit, any install poke and polling until exactly the 24 agents in `desk.bill` plus Notes are live. Boot, mount, file staging, final queries and shutdown are outside this timer.
- The guest checks one Clay revision advance, a typed `/v4/init/noun` scry and a clean shutdown. The exporter checks for a single SHA-256 digest of the full printed init answer **per task** across all limits and builds. It does not publish the digest. These checks cover startup and one application query. They do not compare every persistent noun.
- [vm.csv](data/vm.csv) gives worker CPU, major faults and read bytes over the timed interval. Worker peak RSS is the lifetime high-water mark observed at the end of that interval. Guest peaks and minimum `MemAvailable` sample `/proc/meminfo` every 150 ms over the whole job, including boot and shutdown. Guest swap traffic is the change in `pswpin` and `pswpout` times 4 KiB. PSI `full` totals give seconds of guest memory and I/O stalls. The `vdb` data counters exclude the swap device. Phase samples are cumulative and may be blank if a phase ends between polls.
- [stress.csv](data/stress.csv) covers five separate stock stress runs. Each uses an isolated process group with `MemoryMax=512M`, `MemorySwapMax=0` and `--loom 33`. The kernel OOM killer is recorded by systemd. The two pilots and three matched updates are reported separately from VM means. Further setup runs that test the validator and guest images are also excluded. A setup probe with an untyped cell test fails type checking. The guest validator uses a typed pair for the real init response.
- The one-off harness smoke checks include an early termination of a fake ship as soon as the socket appears. That run faults on the candidate with `-C 50000`. The [option checks](data/options.csv) wait for the first successful reply before stopping the ship. All ten of those checks complete. The early shutdown fault remains unassigned.

## Smaller desks and a clean Groups install

These comparisons run both defaults on the same stock Hoon 135 seed, without a cache flag. The harness checks that Gall starts exactly the expected agents and that Vere exits cleanly. The driver pins the worker to one core and uses the default 2 GiB loom, with each pair on separate cores. The two builds trade cores between rounds. There are eight pairs each on Jars and Harness and four on Groups. The [per-run results](data/desks.csv) include worker peak RSS and CPU time.

```bash
cpu=8
regular=$lab/stock-kernel
mkdir "$regular"
taskset -c "$cpu" python3 -B "$helpers/boot.py" "$lab/stock" "$repos/urbit" "$regular/kernel" --mode stock
python3 -B "$helpers/groups.py" "$lab/stock" "$regular/kernel/pier" "$desk" "$regular/prep" "$cpu" prepare --sand 4
taskset -c "$cpu" "$lab/stock" -F zod -B "$regular/prep/zod/.urb/put/brass.pill" -l -x -t --no-dock -c "$regular/fresh"
python3 -B "$tools/controls/desks.py" 0 4
```

## Shared edits and profiling

Use a fake ship only. This section uses the existing `+squash-pure` arm in Hoon 135. The kernel helper checks both `hoon.hoon` digests. The bootstrap pill is the pinned `bin/brass.pill` in the Urbit checkout. The Groups helper uses `--loom 33` and a 4 MiB sand zone.

```bash
cpu=12
arm=$lab/arm
mkdir "$arm"
taskset -c "$cpu" python3 -B "$helpers/boot.py" "$lab/stock" "$repos/urbit" "$arm/kernel" --mode arm
python3 -B "$helpers/groups.py" "$lab/stock" "$arm/kernel/pier" "$desk" "$arm/prep" "$cpu" prepare --sand 4
taskset -c "$cpu" "$lab/stock" -F zod -B "$arm/prep/zod/.urb/put/brass.pill" -l -x -t --no-dock -c "$arm/fresh"
python3 -B "$helpers/groups.py" "$lab/packed" "$arm/fresh" "$desk" "$arm/installed" "$cpu" install --sand 4 --temporary-cache-size 200000
cp -a "$desk" "$lab/work/bundle/shared"
PYTHONPATH="$lab/tests/reads" python3 -B - "$lab/work/bundle/shared" <<'PY'
from pathlib import Path
from stage import apply_edit, EDITS
import sys
apply_edit(Path(sys.argv[1]), EDITS[-1])
PY
bash "$tools/build.sh" profile
run=$tools/profile/measure.py
python3 -B "$run" plain 14 200000 1 2
limits=(50000 100000 200000)
for round in 3 4 5; do
  for offset in 0 1 2; do
    python3 -B "$run" plain "$cpu" "${limits[(round + offset) % 3]}" "$round"
  done
done
python3 -B "$run" pc 12 200000 1 2
python3 -B "$run" axes 14 200000 1 2
python3 -B "$run" detail 0 200000 1 2
python3 -B "$run" detail 0 50000 1
python3 -B "$run" detail 0 100000 1
python3 -B "$tools/profile/analyze.py"
python3 -B "$tools/profile/export.py"
```

The [profile notes](profile/README.md) explain the samples and counts in `$lab/pc/data`. The sampler requires a static Linux x86-64 binary with symbols, GNU binutils and no other `SIGPROF` user.

## Option forwarding and replay

The control scripts use bubblewrap with an isolated network namespace. They expect a writable **scratch copy** and discard the fake ship after each CLI check. Each replay writes to its own disposable copy. Set `seed` to a stopped test pier at the event before `first`, with the following 16,384 events present in its log.

```bash
mkdir "$lab/flags"
cp -a "$arm/fresh" "$lab/flags/seed"
isolate=$tools/controls/isolate
"$isolate" "$lab/flags" "$lab/stock" python3 -B /scripts/cli.py 50000
"$isolate" "$lab/flags" "$lab/default" python3 -B /scripts/cli.py 200000
last=$((first + 16383))
for round in 1 2 3 4; do
  order=(stock default)
  if (( round % 2 == 0 )); then order=(default stock); fi
  for b in "${order[@]}"; do
    out=$(mktemp -d "$lab/replay.XXXXXXXX")
    cp -a "$seed" "$out/ship"
    taskset -c 14 "$isolate" "$out" "$lab/$b" python3 -B /scripts/replay.py "$first" "$last"
  done
done
```

The [replay timer](controls/replay.py) starts at the event range banner and stops at the final `done` line. It requires the exact range and a successful exit. `play -y --loom 32` suppresses epoch rollover and leaves recorded event mug checks enabled. The benchmark rejects any mug mismatch.
