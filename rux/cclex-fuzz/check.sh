#!/bin/sh
# Differential check: the Rux lexer (rux/cclex/cclex.rux) against FTLC's own lexer (rux/cclex/ref/dump.cpp) on the
# hand-written inputs of edge/ and on seeded random C++ text from fuzz.py gen.
# usage: check.sh [COUNT_PER_SEED]     default COUNT 2000, seeds 1 2 3 4 5 (SEEDS env overrides)
# env: RUL_LANG (builds the port with ruxc) or CCLEX=binary; REFDUMP=binary or FTLC=source tree (builds the reference
#      with ref/build.sh); TMPDIR for scratch files.
# Prints the class of each input's result counts. Exit 1 if any input is DIFF or RUXERR.
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
count=${1:-2000}
seeds=${SEEDS:-1 2 3 4 5}
scratch=${TMPDIR:-/tmp}/cclex-fuzz-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
if [ -z "$CCLEX" ]; then
  root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), or CCLEX to a built port}
  timeout 900 "$root/rux/build/ruxc" "$repo/cclex/cclex.rux" "$scratch/cclex" || { echo "FAIL build"; exit 1; }
  CCLEX="$scratch/cclex"
fi
if [ -z "$REFDUMP" ]; then
  FTLC=${FTLC:?set FTLC to the FTLC source tree, or REFDUMP to a built reference dump}
  timeout 900 sh "$repo/cclex/ref/build.sh" "$FTLC" "$scratch/refdump" || { echo "FAIL build reference"; exit 1; }
  REFDUMP="$scratch/refdump"
fi
export CCLEX REFDUMP
: > "$scratch/all.txt"
python3 -I "$here/fuzz.py" cmp "$here"/edge/*.cpp >> "$scratch/all.txt"
for s in $seeds; do
  python3 -I "$here/fuzz.py" gen "$s" "$count" "$scratch/gen$s" || exit 1
  python3 -I "$here/fuzz.py" cmp "$scratch"/gen$s/*.cpp >> "$scratch/all.txt"
done
echo "inputs by class:"
awk '{print $1}' "$scratch/all.txt" | sort | uniq -c
grep -E '^(DIFF|RUXERR) ' "$scratch/all.txt" | sed 's#.*/##' | head -40
bad=$(grep -cE '^(DIFF|RUXERR) ' "$scratch/all.txt")
[ "$bad" -eq 0 ]
