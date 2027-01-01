#!/usr/bin/env bash
# Build each benchmark in place and restore the clean runtime sources on exit.
set -euo pipefail
ulimit -c 0
out=${1:?absolute output directory}
variant=${2:?stock, warm, full, packed, or dual}
mode=${3:-live}
flags=(-Doptimize=ReleaseFast -Dno-lto=true -j6)
git diff --exit-code HEAD -- pkg/noun pkg/vere
patches=()
cutoff=false
extra=''
apply_test() {
  git apply "$1"
  patches=("$1" "${patches[@]}")
}
cleanup() {
  if [[ -n $extra ]]; then unlink "$extra"; fi
  for patch in "${patches[@]}"; do
    if [[ $patch == tests/greedy/no-alloc.patch ]] && "$cutoff"; then
      sed -i 's/cost_w < 30)/cost_w < 100)/' pkg/noun/zave.c
    fi
    git apply -R "$patch"
  done
}
trap cleanup EXIT
case "$variant" in
  stock) ;;
  warm|full)
    apply_test tests/greedy/warm.patch
    if [[ $variant == full ]]; then apply_test tests/greedy/at-capacity.patch; fi
    ;;
  packed|dual)
    for patch in base warm admit; do apply_test "tests/admission/$patch.patch"; done
    apply_test tests/greedy/no-alloc.patch
    sed -i 's/cost_w < 100)/cost_w < 30)/' pkg/noun/zave.c
    cutoff=true
    if [[ $variant == dual ]]; then apply_test tests/greedy/dual.patch; fi
    ;;
  *) exit 2 ;;
esac
case "$mode" in
  live) ;;
  ford|pressure)
    test ! -e pkg/vere/ford-bench.h
    apply_test tests/ford/probe.patch
    cp tests/ford/bench.h pkg/vere/ford-bench.h
    extra=pkg/vere/ford-bench.h
    if [[ $mode == pressure ]]; then
      [[ $variant == stock || $variant == packed ]] || exit 2
      apply_test tests/greedy/pressure.patch
      if [[ $variant == packed ]]; then apply_test tests/greedy/skips.patch; fi
      sed -i '1i #define FORD_PRESSURE' "$extra"
    fi
    variant=$mode$variant
    ;;
  count)
    test ! -e pkg/vere/callgrind.h
    include=${VALGRIND_INCLUDE:-/usr/include/valgrind}
    test -f "$include/callgrind.h"
    apply_test tests/greedy/count.patch
    printf '#include "%s/callgrind.h"\n' "$(realpath "$include")" > pkg/vere/callgrind.h
    extra=pkg/vere/callgrind.h
    flags+=(-Dtarget=x86_64-linux-musl)
    variant=count$variant
    ;;
  check)
    if [[ $variant == dual ]]; then apply_test tests/greedy/check.patch; fi
    if [[ $variant == full || $variant == packed ]]; then
      apply_test tests/greedy/admission-test.patch
    fi
    for width in false true; do
      zig build hashtable-test nock-test equality-test -Dvere64="$width" "${flags[@]}"
    done
    exit
    ;;
  *) exit 2 ;;
esac
zig build "${flags[@]}" -p "$out/$variant"
