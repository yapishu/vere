#!/usr/bin/env bash
# Run from the repository root with a clean runtime checkout.
set -euo pipefail
ulimit -c 0
out=${1:?absolute output directory}
variant=${2:?stock, trace, warm, a30, a100, a300, or grow}
mode=${3:-live}
dir=tests/admission
git diff --exit-code HEAD -- pkg/noun pkg/vere
test ! -e pkg/vere/ford-bench.h
patches=()
ford=false
cutoff=100
apply_test() {
  git apply "$1"
  patches=("$1" "${patches[@]}")
}
cleanup() {
  if "$ford"; then unlink pkg/vere/ford-bench.h; fi
  if [[ $cutoff != 100 ]]; then
    sed -i "s/cost_w < $cutoff)/cost_w < 100)/" pkg/noun/zave.c
  fi
  for patch in "${patches[@]}"; do git apply -R "$patch"; done
}
trap cleanup EXIT
case "$variant" in
  stock) ;;
  trace) apply_test "$dir/base.patch"; apply_test "$dir/trace.patch" ;;
  warm) apply_test "$dir/warm.patch" ;;
  a30|a100|a300|grow)
    apply_test "$dir/base.patch"
    apply_test "$dir/warm.patch"
    apply_test "$dir/admit.patch"
    if [[ $variant == grow ]]; then
      apply_test "$dir/grow.patch"
    else
      cutoff=${variant#a}
      sed -i "s/cost_w < 100)/cost_w < $cutoff)/" pkg/noun/zave.c
    fi
    ;;
  *) exit 2 ;;
esac
flags=(-j4 -Doptimize=ReleaseFast -Dno-lto=true)
case "$mode" in
  live) ;;
  ford)
    apply_test tests/ford/probe.patch
    cp tests/ford/bench.h pkg/vere/ford-bench.h
    ford=true
    variant="ford$variant"
    ;;
  check)
    if [[ $variant == grow ]]; then apply_test "$dir/check.patch"; fi
    zig build hashtable-test nock-test equality-test "${flags[@]}"
    exit
    ;;
  *) exit 2 ;;
esac
zig build "${flags[@]}" -p "$out/$variant"
