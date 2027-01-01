#!/usr/bin/env bash
# Run on stopped, disposable fake ships with the same Groups revision plan.
set -euo pipefail
ulimit -c 0
probe=$1
base=$2
hoon=$3
out=$4
cpu=$5
mkdir "$out"

run() {
  local path=$1
  shift
  python3 -B tests/lemmas/run.py "$probe" "$seed" "$out/$path" "$cpu" "$@"
}

library=(6:lib/search 7:lib/search 8:lib/search)
apps=()
for rev in 6 7 8; do
  for name in chat channels search notes; do apps+=("$rev:app/$name"); done
done

trial() (
  local mode=$1 seed=$base
  mkdir "$out/$mode"
  export LM_JAM=1
  case "$mode" in
    model*) export LM_ORDER=1 ;;
    hoon*) seed=$hoon ;;
  esac
  case "$mode" in
    *-mask) export LM_CLEAN=1 ;;
    *-canon) export LM_CLEAN=1 LM_CANON=1 ;;
    *-put) export LM_CLEAN=1 LM_CANON=1 LM_PUT=1 ;;
  esac
  run "$mode/lib" "${library[@]}"
  case "$mode" in
    *-canon|*-put)
      for rev in 6 7; do LM_DETAIL=1 run "$mode/r$rev" "$rev:lib/search"; done ;;
  esac
  case "$mode" in
    *-mask|*-put) ;;
    *) run "$mode/shift" "${apps[@]}" ;;
  esac
)

for kind in base model hoon; do
  trial "$kind"
  trial "$kind-mask"
  trial "$kind-canon"
done
for kind in base model; do trial "$kind-put"; done

seed=$base LM_PLAIN=1 run base-app-time "${apps[@]}"
seed=$hoon LM_PLAIN=1 run hoon-app-time "${apps[@]}"
for i in 1 2 3; do
  seed=$base LM_PLAIN=1 run "base-timing-$i" "${library[@]}"
  seed=$hoon LM_PLAIN=1 run "hoon-timing-$i" "${library[@]}"
done

index=$(python3 -B tests/type-order/report.py "$out" index)
for rev in 6 7; do
  seed=$base LM_CLEAN=1 LM_CANON=1 LM_ORDER=1 LM_DETAIL=1 LM_FORK=$index \
    run "putdump$rev" "$rev:lib/search"
done
python3 -B tests/type-order/report.py "$out" > "$out/results.json"
