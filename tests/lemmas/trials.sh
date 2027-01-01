#!/usr/bin/env bash
# Run from the Vere root with a private, stopped fake zod.
set -euo pipefail
ulimit -c 0
probe=$1
pier=$2
desk=$3
out=$4
cpu=$5
mkdir "$out"
run() {
  local name=$1
  shift
  python3 -B tests/lemmas/run.py "$probe" "$pier" "$out/$name" "$cpu" "$@"
}
pair() {
  local name=$1 start=$2 rev app
  shift 2
  local plan=()
  for rev in "$start" "$((start+1))"; do
    for app in "$@"; do plan+=("$rev:app/$app"); done
  done
  run "$name" "${plan[@]}"
}

mapfile -t agents < <(grep -oE '%[a-z-]+' "$desk/desk.bill" | tr -d '%')
test "${#agents[@]}" -eq 24
search=(chat channels search notes)
pair rail 2 "${agents[@]}" notes
pair types 3 "${search[@]}"
pair groups 4 groups
pair scope 5 "${search[@]}"
pair shift 6 "${search[@]}"
pair body 7 "${search[@]}"
pair docket 8 "${search[@]}"
LM_CLEAN=1 pair normshift 6 "${search[@]}"
LM_PLAIN=1 pair plain 6 "${search[@]}"
run short 6:lib/search 7:lib/search
run small 7:lib/search 8:lib/search 9:lib/search

for rev in 6 7; do
  LM_DETAIL=1 run "cold$rev" "$rev:lib/search"
  LM_DETAIL=1 LM_CLEAN=1 run "norm$rev" "$rev:lib/search"
done
LM_DETAIL=1 run cold6b 6:lib/search
index=$(python3 -B tests/lemmas/events.py "$out")
for rev in 6 7; do
  LM_DETAIL=1 LM_CLEAN=1 LM_FORK="$index" run "set$rev" "$rev:lib/search"
done
python3 -B tests/lemmas/events.py "$out" members
python3 -B tests/lemmas/analyze.py "$out" > "$out/results.json"
