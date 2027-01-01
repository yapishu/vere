#!/usr/bin/env bash
# Build the plain controls and the four halt-label offsets on x86-64 Linux.
set -euo pipefail
ulimit -c 0
out=$(realpath "${1:?new output directory}")
here=$(dirname "$(realpath "$0")")
base=b1a32152f3b718c5e1d4c5d50304fc2e132e83fd
warm=a4a3079ae92873b291fc8045dfd15e18418dc002
packed=c954bd121485f358aa6611cad1de552367131a70

variants=(warm packed out)
flags=(-Dno-lto=true)
case ${2-} in
  --lto)
    # Run from the candidate so the binary embeds the measured revision.
    base=$packed
    variants=(warm packed)
    flags=(-Dtarget=x86_64-linux-musl)
    ;;
  "") ;;
  *) echo "usage: $0 OUTPUT [--lto]" >&2; exit 2 ;;
esac

git diff --exit-code HEAD -- pkg/noun pkg/vere
git diff --exit-code "$base" -- pkg/noun pkg/vere
mkdir "$out"
git diff "$base" "$warm" -- pkg/noun > "$out/warm.patch"
git diff "$base" "$packed" -- pkg/noun > "$out/packed.patch"

build_binary() {
  zig build -j6 -Doptimize=ReleaseFast "${flags[@]}" -p "$out/bin/$1"
  ln -s "$out/bin/$1/x86_64-linux-musl/urbit" "$out/$1"
}

# Undo just the patches this invocation applies, in reverse order.
patches=()
apply_variant() {
  git apply "$1"
  patches=("$1" "${patches[@]}")
}
restore_sources() {
  for patch in "${patches[@]}"; do
    if [[ $patch == "$here/layout-pad.patch" ]]; then
      sed -i 's/^#define U3_LAYOUT_PAD .*/#define U3_LAYOUT_PAD 0/' pkg/noun/nock.c
    fi
    git apply -R "$patch"
  done
}

for v in "${variants[@]}"; do
  (
    trap restore_sources EXIT
    if [[ $v == out ]]; then
      apply_variant "$out/packed.patch"
      apply_variant "$here/out-of-loop.patch"
    elif [[ -s $out/$v.patch ]]; then
      apply_variant "$out/$v.patch"
    fi
    build_binary "$v-plain"
    apply_variant "$here/layout-pad.patch"
    for pad in 0 16 32 48; do
      sed -i "s/^#define U3_LAYOUT_PAD .*/#define U3_LAYOUT_PAD $pad/" pkg/noun/nock.c
      build_binary "$v-$pad"
    done
  )
  git diff --exit-code HEAD -- pkg/noun pkg/vere
done
python3 -B "$here/check.py" "$out" "${variants[@]}" > "$out/layout.json"
