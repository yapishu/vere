# Installing Tlon Groups with +squash-pure

The separate arm saves about 109 seconds on both a first install and
an update of the bundled Groups desk. Across two performance-core
pairs per action, mean install time falls from 254.26 to 145.69 seconds
(42.7%) and mean update time from 229.71 to 120.49 seconds (47.5%).
Worker peak RSS differs by less than 1 MiB within every pair.

The [Groups desk](https://github.com/tloncorp/tlon-apps/tree/808ab970f9c1380f9f811d7a6e5707f4cbd0345b/desk)
is Tlon 12.7.0 on `tlon-apps/develop`. The [Hoon patch](squash-pure-arm.patch)
is the only source difference between kernels. Both use
[Arvo e1503d28f5](https://github.com/urbit/urbit/tree/e1503d28f5d9d0d5622d74eeb96d19e5c1b2ea56)
and the same uninstrumented 32-bit Vere built from develop runtime
sources at `b1a32152f3`.

## Matched trials

Each row times a concurrent pair on distinct physical cores of an
i7-12700K. Pairs overlap with other trials and host activity. Paired
columns give stock first and the separate arm second. CPU numbers
identify Linux logical processors. Times are seconds. [Raw measurements](groups.json)
include the split at Clay's revision notification.

| Action | Core class | CPUs | Stock | Arm | Less time | Worker CPU (s) | Worker peak (MiB) |
|---|---|---|---:|---:|---:|---:|---:|
| Install | performance | 10 / 8 | 256.66 | 146.64 | 42.9% | 255.91 / 145.91 | 327.6 / 327.0 |
| Install | performance | 6 / 4 | 251.87 | 144.74 | 42.5% | 251.18 / 144.06 | 327.6 / 327.1 |
| Install | efficiency | 16 / 18 | 412.55 | 231.69 | 43.8% | 411.78 / 230.81 | 328.3 / 327.9 |
| Update | performance | 0 / 2 | 235.95 | 122.14 | 48.2% | 235.55 / 121.45 | 426.4 / 426.7 |
| Update | performance | 12 / 14 | 223.47 | 118.83 | 46.8% | 223.06 / 118.30 | 425.9 / 426.3 |
| Update | efficiency | 17 / 19 | 380.45 | 192.80 | 49.3% | 380.00 / 192.36 | 426.2 / 426.5 |

For a new desk the commit takes 0.94–1.54 seconds, with nearly all
elapsed time in activation. On the live desk the commit accounts for
all but 0.24–0.35 seconds. Timing only the commit on a new desk would
miss the cost of starting Groups.

Every timed copy has the same checksum over its mounted desk. All
12 reach 25 live agents and pass the initialization scry. Separate
copies of the fresh ships also pass the [live compiler checks](live.py)
for arm identity, block union, lazy effects and resolver failure.
Pilot runs for tuning the agent check are excluded. Concurrent fake
ships can log mDNS registration errors. The local driver uses the
ship's Unix socket throughout.

## What the clock covers

* **Install** starts with a fresh fake zod booted from an uncached
  brass pill containing only the matching kernel, base and Landscape.
  Create a minimal Groups desk and mount it before timing. The clock
  starts at the local commit request and includes the subsequent
  `|install our %groups`.
* **Update** starts with a copy of the fake zod from the repository
  brass [source upgrade](integration.md). It runs the bundled Groups.
  Mount that desk and replace its contents with the same assembled
  files. The clock starts at the local commit request. Gall reloads
  agents on this live desk automatically.

Both cases use fresh copies of stopped piers for each trial. The
[driver](groups.py) waits for Clay to publish the next revision and
then for Gall to report every expected agent running. The 24 names in
`desk.bill` plus [Notes started by Channels](https://github.com/tloncorp/tlon-apps/blob/808ab970f9c1380f9f811d7a6e5707f4cbd0345b/desk/app/channels.hoon#L832-L851)
make 25. Gall can also report stopped agents. After timing, a Groups
`/v4/init` scry must return empty groups and foreigns on the test ship.

Times include local click calls and their response latency. Clay and
Gall can do work in the same event, so the commit and activation
intervals describe observations at the client. The worker CPU column
uses Linux user plus system time for the Vere worker over the same
window. Peak RSS is that worker's high-water mark since startup.

These tests exclude boot, mounting, copying files into the mount,
network distribution, web assets and client rendering. The update
covers a bundled app with no personal history. The results do not
measure incremental updates between adjacent releases, migrations of
large personal datasets or ordinary messaging.

## Reproduce

Use the Linux dependencies and build instructions in
[integration.md](integration.md), plus rsync and the Groups build
dependencies (just and Go yq v4). Set `TLON` to the tlon-apps checkout
with the pinned commit available. Assemble once in a new directory.

```sh
rev=808ab970f9c1380f9f811d7a6e5707f4cbd0345b
mkdir "$out/src"
git -C "$TLON" archive "$rev" desk desk-deps.yaml justfile scripts/backend/fetch-deps.sh |
  tar -xC "$out/src"
(cd "$out/src" && just fetch && just assemble . desk-out 808ab970f9c1)
desk="$out/src/desk-out"
(cd "$desk" && find . -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum | sha256sum)
```

The manifest pins 20 base, four Landscape and two MCP files. The
assembled desk has 737 files. With LF line endings and the commit
stamp above the checksum over the sorted checksum list is
`feb5d6b658b3ed7f47ac5c9a7bd6682d2e98e781927afe5eae05391cb5e8fb64`.

Prepare the two sets of starting piers. Use separate local ports for
concurrent runs. Run from the Vere repository root.

```sh
for mode in stock arm
do
  src="$out/$mode"
  python3 -B tests/squash/boot.py "$vere" "$URBIT" "$src" --mode "$mode"
  python3 -B tests/squash/groups.py "$vere" "$src/pier" "$desk" "$src/prep" 4 prepare
  "$vere" -F zod -B "$src/prep/zod/.urb/put/brass.pill" -l -x -t --no-dock -c "$src/fresh"
done
```

Run each pair on separate physical cores of the same class. Use new
trial names for repeats.

```sh
trial() {
  mode=$1
  cpu=$2
  action=$3
  name=$4
  pier="$out/$mode/pier"
  if test "$action" = install; then pier="$out/$mode/fresh"; fi
  python3 -B tests/squash/groups.py "$vere" "$pier" "$desk" "$out/$mode-$name" "$cpu" "$action"
}
trial stock 10 install ia &
trial arm 8 install ia &
wait
trial stock 0 update ua &
trial arm 2 update ua &
wait
```
