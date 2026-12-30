#!/bin/sh
# Tests of ccstruct.rux against the reference (ref/structure.cpp, FTLC's own structure()).
#
# usage: check.sh [RANDOM_COUNT [MAXBLOCKS]]      (default: 300 graphs of at most 12 blocks, one seed, plus
#                                                   100 graphs of at most 32 blocks)
#
# Needs RUL_LANG (a built Rux checkout) and either REF (a built reference, see ref/build.sh) or FTLC_SRC (the FTLC
# source tree to build the reference from). Scratch files go to $TMPDIR (set it to a private directory).
#
#   tests/hand/NAME.graph      the output of ccstruct must be NAME.expected, and the reference must give the same
#   tests/limit/NAME.graph     ccstruct must end with status 3 and print nothing (the graph is beyond its limits)
#   tests/bad/NAME.graph       ccstruct and the reference must both end with status 2 (malformed)
#   random graphs (ref/gen.cpp, fixed seed)   ccstruct and the reference must print the same bytes; a graph that
#                              ccstruct refuses with status 3 is counted as unsupported, not as a difference
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/ccstruct-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
count=${1:-300}
maxb=${2:-12}
seed=${SEED:-20261230}

if [ -z "$REF" ]; then
  : "${FTLC_SRC:?set FTLC_SRC to the FTLC source tree, or REF to a built reference}"
  sh "$here/ref/build.sh" "$FTLC_SRC" "$scratch/structure_ref" || { echo "FAIL build reference"; exit 1; }
  REF="$scratch/structure_ref"
fi
timeout 900 "$root/rux/build/ruxc" "$here/ccstruct.rux" "$scratch/ccstruct" || { echo "FAIL build ccstruct"; exit 1; }
g++ -O1 -std=c++23 -o "$scratch/gen" "$here/ref/gen.cpp" || { echo "FAIL build gen"; exit 1; }

same=0; diff=0; refused=0; unsup=0; bad=0
run() { timeout 60 "$1" < "$2" > "$3" 2>/dev/null; }

# hand-written graphs
for g in "$here"/tests/hand/*.graph; do
  name=${g%.graph}
  run "$scratch/ccstruct" "$g" "$scratch/out"; st=$?
  if [ "$st" -eq 0 ] && cmp -s "$scratch/out" "$name.expected"; then same=$((same + 1)); else diff=$((diff + 1)); echo "DIFFERENT (status $st) $g"; fi
  timeout 60 "$REF" "$g" > "$scratch/ref" 2>/dev/null
  cmp -s "$scratch/ref" "$name.expected" || { diff=$((diff + 1)); echo "REFERENCE DIFFERS FROM $name.expected"; }
done

# graphs beyond the limits: refused with status 3, nothing printed
for g in "$here"/tests/limit/*.graph; do
  [ -f "$g" ] || continue
  run "$scratch/ccstruct" "$g" "$scratch/out"; st=$?
  if [ "$st" -eq 3 ] && [ ! -s "$scratch/out" ]; then refused=$((refused + 1)); else diff=$((diff + 1)); echo "NOT REFUSED (status $st) $g"; fi
done

# malformed graphs: status 2 from both
for g in "$here"/tests/bad/*.graph; do
  [ -f "$g" ] || continue
  run "$scratch/ccstruct" "$g" "$scratch/out"; st=$?
  timeout 60 "$REF" "$g" > /dev/null 2>&1; rst=$?
  if [ "$st" -eq 2 ] && [ "$rst" -eq 2 ] && [ ! -s "$scratch/out" ]; then bad=$((bad + 1)); else diff=$((diff + 1)); echo "BAD INPUT (status $st, reference $rst) $g"; fi
done

# random graphs
random_run() {
  dir="$scratch/rand$1"
  mkdir -p "$dir" || exit 1
  "$scratch/gen" "$seed$1" "$2" "$3" "$dir" || { echo "FAIL gen"; exit 1; }
  for g in "$dir"/g*.graph; do
    run "$scratch/ccstruct" "$g" "$scratch/out"; st=$?
    if [ "$st" -eq 3 ]; then unsup=$((unsup + 1)); continue; fi
    timeout 60 "$REF" "$g" > "$scratch/ref" 2>/dev/null; rst=$?
    if [ "$st" -eq 0 ] && [ "$rst" -eq 0 ] && cmp -s "$scratch/out" "$scratch/ref"; then
      same=$((same + 1))
    else
      diff=$((diff + 1)); echo "DIFFERENT (status $st, reference $rst) $g"
    fi
  done
}
random_run 1 "$count" "$maxb"
random_run 2 100 32

echo "ccstruct: hand and random same $same, different $diff, refused beyond limits $refused, malformed refused $bad, unsupported (status 3) $unsup"
[ "$diff" -eq 0 ]
