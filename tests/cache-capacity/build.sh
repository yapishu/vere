#!/usr/bin/env bash
# Run from the pinned research branch. Build one source variant at a time.
set -euo pipefail
umask 077
base=$(realpath "$(dirname "$0")")
cd "$(git rev-parse --show-toplevel)"
: "${CAPACITY_LAB:?Set CAPACITY_LAB to a private scratch directory}"
lab=$(realpath "$CAPACITY_LAB")
stock=b1a32152f3b718c5e1d4c5d50304fc2e132e83fd
candidate=be0a5942643834888f3525d9ed6cc0dbda5aeca8
warm=a4a3079ae92873b291fc8045dfd15e18418dc002
packed=c954bd121485f358aa6611cad1de552367131a70

if [[ $lab = *','* || $# != 1 || ( $1 != runtime && $1 != profile ) ]]; then
  echo "Use build.sh runtime or build.sh profile and a scratch path without commas" >&2
  exit 2
fi
git diff --exit-code HEAD -- pkg
git diff --exit-code "$candidate" HEAD -- pkg
git cat-file -e "$packed^{commit}"
mkdir -p "$lab/bin" "$lab/pc"
delta=$(mktemp "$lab/variant.XXXXXXXX")
patches=()

restore() {
  local i
  for (( i=${#patches[@]}-1; i>=0; i-- )); do
    git apply -R "${patches[i]}"
  done
  patches=()
}
cleanup() {
  restore
  unlink "$delta"
}
trap cleanup EXIT

apply_change() {
  git apply "$1"
  patches+=("$1")
}

build() {
  local name=$1 rev=$2 link=$lab/$1
  git diff --no-ext-diff "$candidate" "$rev" -- pkg > "$delta"
  if [[ -s $delta ]]; then apply_change "$delta"; fi
  git diff --exit-code "$rev" -- pkg
  if [[ $1 = pc || $1 = detail || $1 = axes ]]; then
    link=$lab/pc/$1
    apply_change "$base/profile/pc.patch"
    if [[ $1 != pc ]]; then apply_change "$base/profile/$1.patch"; fi
  fi
  zig build -Doptimize=ReleaseFast -Dtarget=x86_64-linux-musl -j4 -p "$lab/bin/$name"
  ln -s "$lab/bin/$name/x86_64-linux-musl/urbit" "$link"
  test -x "$link"
  restore
  git diff --exit-code HEAD -- pkg
}

if [[ $1 = runtime ]]; then
  build default "$candidate"
  build stock "$stock"
  build warm "$warm"
  build packed "$packed"
else
  for name in pc detail axes; do build "$name" "$packed"; done
  objdump -d --disassemble=u3r_at "$lab/pc/axes" > "$lab/pc/axes.s"
fi
