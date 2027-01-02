#!/usr/bin/env bash
# Compare replacement policies with the same GC marking code and text layout.
set -euo pipefail
ulimit -c 0
out=$(realpath "${1:?new output directory}")
mkdir "$out"
base=c954bd121485f358aa6611cad1de552367131a70
git diff --exit-code HEAD -- pkg/noun pkg/vere
git diff HEAD "$base" -- pkg/noun/zave.c > "$out/base.patch"
test -s "$out/base.patch"
for offset in 0 16 32 48 64; do
  for policy in test base; do
    (
      patches=()
      apply_probe() {
        git apply "$1"
        patches=("$1" "${patches[@]}")
      }
      undo_probes() {
        for file in "${patches[@]}"; do git apply --reverse "$file"; done
      }
      trap undo_probes EXIT
      if [[ $policy = base ]]; then apply_probe "$out/base.patch"; fi
      if (( offset )); then
        cat > "$out/$policy-$offset.patch" <<PATCH
--- a/pkg/noun/allocate.c
+++ b/pkg/noun/allocate.c
@@ -3186,4 +3186,5 @@
 u3m_quac*
 u3a_mark_road()
 {
+  __asm__ volatile (".fill $offset, 1, 0x90");
   u3m_quac** qua_u = c3_malloc(sizeof(*qua_u) * 18);
PATCH
        apply_probe "$out/$policy-$offset.patch"
      fi
      dir="$out/bin/$policy-$offset"
      zig build -j3 -Doptimize=ReleaseFast -Dtarget=x86_64-linux-musl -p "$dir"
      ln -s "$dir/x86_64-linux-musl/urbit" "$out/$policy-$offset"
      echo "$policy $offset"
      nm -S "$out/$policy-$offset" | grep -E ' t (_n_burn|u3a_gain|u3z_toss)$'
    )
    git diff --exit-code HEAD -- pkg/noun pkg/vere
  done
done
