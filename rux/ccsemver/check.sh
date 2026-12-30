#!/bin/sh
# Tests of ccsemver.rux against the reference harness (ref/harness.cpp, FTLC's own src/driver/semver.h).
# usage: FTLC_SRC=/path/to/ftlc-tree [REF=path/to/harness] [SEEDS="1 2 3"] [COUNT=1000] [CHUNKS=5] sh check.sh
# FTLC_SRC is an FTLC 0.4.28 source tree (only its src/driver/semver.h is used). REF, when set, is a prebuilt harness.
# Compared: tests/hand/*.txt, CHUNKS files of COUNT random cases for each seed (ref/gen.py), and tests/status/N/*.txt, whose ccsemver
# and harness exit status must both be N with no output. Every output must match byte for byte.
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/ccsemver-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/ccsemver.rux" "$scratch/ccsemver" || { echo "FAIL build"; exit 1; }
ref=$REF
if [ -z "$ref" ]; then
  : "${FTLC_SRC:?set FTLC_SRC to an FTLC 0.4.28 source tree}"
  sh "$here/ref/build.sh" "$FTLC_SRC" "$scratch/harness" || { echo "FAIL build of the reference"; exit 1; }
  ref="$scratch/harness"
fi
seeds=${SEEDS:-"1 2 3 4 5 6 7 8 9 10"}
count=${COUNT:-1000}
chunks=${CHUNKS:-5}
same=0; diff=0
compare_case() {   # compare_case NAME INPUT_FILE
  timeout 60 "$scratch/ccsemver" < "$2" > "$scratch/out" 2>"$scratch/err"; st=$?
  timeout 60 "$ref" < "$2" > "$scratch/ref" 2>/dev/null; rst=$?
  if [ "$st" -eq "$rst" ] && cmp -s "$scratch/out" "$scratch/ref" && { [ "$1" = "${1#seed}" ] || [ -s "$scratch/ref" ]; }; then
    same=$((same + 1))
  else
    diff=$((diff + 1)); echo "DIFFERENT $1 (status $st, reference $rst)"
  fi
}
for f in "$here"/tests/hand/*.txt; do
  [ -f "$f" ] || continue
  compare_case "$f" "$f"
done
# each seed gives CHUNKS files of COUNT cases; a file stays under the 1000000 byte input limit of ccsemver.rux
for s in $seeds; do
  k=0
  while [ "$k" -lt "$chunks" ]; do
    python3 -I "$here/ref/gen.py" "$((s * 1000 + k))" "$count" > "$scratch/cases" || { echo "FAIL gen $s"; exit 1; }
    compare_case "seed $s chunk $k" "$scratch/cases"
    k=$((k + 1))
  done
done
for d in "$here"/tests/status/*/; do
  want=$(basename "$d")
  for f in "$d"*.txt; do
    [ -f "$f" ] || continue
    timeout 60 "$scratch/ccsemver" < "$f" > "$scratch/out" 2>/dev/null; st=$?
    timeout 60 "$ref" < "$f" > "$scratch/ref" 2>/dev/null; rst=$?
    if [ "$st" -eq "$want" ] && [ "$rst" -eq "$want" ] && [ ! -s "$scratch/out" ] && [ ! -s "$scratch/ref" ]; then
      same=$((same + 1))
    else
      diff=$((diff + 1)); echo "STATUS $f: ccsemver $st, reference $rst, want $want"
    fi
  done
done
echo "ccsemver: $same same, $diff different"
[ "$diff" -eq 0 ]
