#!/usr/bin/env bash
# Build one probe at a time in a clean checkout, leaving runtime files alone on exit.
set -euo pipefail
root=$(git rev-parse --show-toplevel)
cd "$root"
base=tests/ordered
out=$1
mode=$2
test ! -e "$out/bin/$mode"
args=(-Dtarget=x86_64-linux-musl -Doptimize=ReleaseFast -j5)
changes=()
header=
temp=$(mktemp -d)
cleanup_ordered() {
    if [[ -n $header && -f $header ]] && cmp -s "$header" "$temp/header"; then
        unlink "$header"
    fi
    for ((i=${#changes[@]}-1; i>=0; i--)); do
        git apply --reverse "${changes[i]}"
    done
    rm -f "$temp/header"
    rmdir "$temp"
}
trap cleanup_ordered EXIT
apply_ordered() {
    git apply "$base/$1.patch"
    changes+=("$base/$1.patch")
}
git diff --exit-code HEAD -- pkg/noun pkg/vere
case "$mode" in
    live) ;;
    history)
        args+=(-Dno-lto=true)
        cp "$base/history.h" "$temp/header"
        apply_ordered history
        ;;
    ford|harness|cells)
        cp "$base/ford.h" "$temp/header"
        if [[ $mode != ford ]]; then
            patch --fuzz=0 -s "$temp/header" "$base/harness.patch"
        fi
        if [[ $mode == cells ]]; then
            patch --fuzz=0 -s "$temp/header" "$base/cell-log.patch"
            apply_ordered cells
            args+=(-Dno-lto=true)
        fi
        apply_ordered ford
        ;;
    *) echo "choose live, history, ford, harness or cells" >&2; exit 1 ;;
esac
if [[ -e $temp/header ]]; then
    file=pkg/vere/ford-sand.h
    if [[ $mode == history ]]; then file=pkg/vere/history.h; fi
    (set -C; cat "$temp/header" > "$file")
    header=$file
fi
zig build "${args[@]}" -p "$out/bin/$mode"
