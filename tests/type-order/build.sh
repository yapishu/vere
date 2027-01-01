#!/usr/bin/env bash
# Install the offline probe in a clean checkout for one build.
set -euo pipefail
prefix=$1
git diff --exit-code HEAD -- pkg/noun pkg/vere
files=(pkg/vere/ford-bench.h pkg/noun/{lemma.h,lemma.inc,members.inc,order.inc})
for path in "${files[@]}"; do
  if [[ -e $path || -L $path ]]; then
    echo "Already present: $path" >&2
    exit 1
  fi
done
git apply tests/ford/probe.patch tests/lemmas/probe.patch
patched=false
cleanup() {
  if [[ $patched = true ]]; then git apply -R tests/type-order/probe.patch; fi
  git apply -R tests/lemmas/probe.patch tests/ford/probe.patch
  for path in "${files[@]}"; do
    if [[ -f $path ]]; then unlink "$path"; fi
  done
}
trap cleanup EXIT
cp tests/lemmas/driver.h pkg/vere/ford-bench.h
cp tests/lemmas/trace.h pkg/noun/lemma.h
cp tests/lemmas/trace.inc pkg/noun/lemma.inc
cp tests/lemmas/members.inc tests/type-order/order.inc pkg/noun/
git apply tests/type-order/probe.patch
patched=true
zig build -j8 -Doptimize=ReleaseFast -Dno-lto=true -p "$prefix"
