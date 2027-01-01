#!/usr/bin/env bash
# Build the reference and candidate in a clean runtime checkout.
set -euo pipefail
out=$1
git diff --exit-code HEAD -- pkg/noun pkg/vere
test ! -e pkg/noun/jets/f/ut_play.c
test ! -e pkg/vere/ford-bench.h
probe=false
jet=false
count=false
hits=false
cleanup() {
  if $hits; then git apply -R tests/play/hits.patch; fi
  if $count; then git apply -R tests/play/count.patch; fi
  if $jet; then git apply -R tests/play/jet.patch; fi
  if $probe; then
    git apply -R tests/ford/probe.patch
    unlink pkg/vere/ford-bench.h
  fi
}
trap cleanup EXIT
build() {
  zig build -j8 -Doptimize=ReleaseFast -Dno-lto=true -p "$out/$1"
}
build stock
git apply tests/ford/probe.patch
probe=true
cp tests/ford/bench.h pkg/vere/ford-bench.h
build fordstock
git apply tests/play/jet.patch
jet=true
build fordplay
git apply -R tests/ford/probe.patch
unlink pkg/vere/ford-bench.h
probe=false
build play
git apply -R tests/play/jet.patch
jet=false
git apply tests/play/count.patch
count=true
build capstock
git apply tests/play/jet.patch
jet=true
git apply tests/play/hits.patch
hits=true
build capplay
