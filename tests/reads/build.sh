#!/usr/bin/env bash
# Apply only the hooks for one build. All runtime files revert on exit.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
base=tests/reads
if (( $# < 2 || $# > 4 )); then
  echo "usage: bash $base/build.sh PREFIX live|plain|count|trace|ranges [develop|packed] [patch]" >&2
  exit 2
fi
out=$1
mode=$2
stack=${3:-develop}
[[ $stack = develop || $stack = packed ]]
[[ $mode = count || $mode = trace || $mode = plain || $mode = ranges || $mode = live ]]
test ! -e "$out"
git diff --exit-code HEAD -- pkg/noun pkg/vere
test ! -e pkg/noun/reads.inc
test ! -e pkg/vere/ford-sand.h
patches=()
temp=$(mktemp -d)
remove_probes() {
  if cmp -s pkg/noun/reads.inc "$temp/inc"; then unlink pkg/noun/reads.inc; fi
  if cmp -s pkg/vere/ford-sand.h "$temp/driver"; then unlink pkg/vere/ford-sand.h; fi
  for ((i=${#patches[@]}-1; i>=0; i--)); do
    git apply --reverse "${patches[i]}"
  done
  if test -f "$temp/driver"; then unlink "$temp/driver"; fi
  if test -f "$temp/inc"; then unlink "$temp/inc"; fi
  if test -f "$temp/packed.patch"; then unlink "$temp/packed.patch"; fi
  rmdir "$temp"
}
trap remove_probes EXIT
apply_probe() {
  git apply "$1"
  patches+=("$1")
}
args=(-Doptimize=ReleaseFast -Dtarget=x86_64-linux-musl -j4)
if [[ $stack = packed ]]; then
  git diff b1a32152f3b718c5e1d4c5d50304fc2e132e83fd \
           c954bd121485f358aa6611cad1de552367131a70 -- pkg/noun >"$temp/packed.patch"
  apply_probe "$temp/packed.patch"
fi
if (( $# == 4 )); then
  apply_probe "$4"
fi
if [[ $mode = live ]]; then
  zig build "${args[@]}" -p "$out"
  exit 0
fi
apply_probe tests/ordered/ford.patch
if [[ $mode = plain ]]; then
  cat "$base/count.inc" "$base/driver.h" >"$temp/driver"
else
  if [[ $mode = count ]]; then
    apply_probe "$base/count.patch"
    cp "$base/count.inc" "$temp/inc"
  else
    apply_probe "$base/trace.patch"
    if [[ $mode = ranges ]]; then apply_probe "$base/ranges.patch"; fi
    cat "$base/values.inc" "$base/$mode.inc" >"$temp/inc"
  fi
  cp "$temp/inc" pkg/noun/reads.inc
  cp "$base/driver.h" "$temp/driver"
  args+=(-Dno-lto=true)
fi
cp "$temp/driver" pkg/vere/ford-sand.h
zig build "${args[@]}" -p "$out"
