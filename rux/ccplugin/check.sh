#!/bin/sh
# Tests of the Rux plugin helpers ccplugin.rux against FTLC's own functions (ref/harness.cpp).
# usage: check.sh [SCENARIO...]   (default: every tests/*.scn)
# Each scenario is run through ccplugin and through the reference built from FTLC's source tree; their stdout and exit
# status must be the same. FTLC_SRC is the FTLC source tree (default: the read-only reference copy), FTLC the ftlc to
# build the reference with (default: FTLC_SRC/build/stage2). Scratch files go to $TMPDIR (set it to a private
# directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
ftlc_src=${FTLC_SRC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base}
ftlc=${FTLC:-$ftlc_src/build/stage2}
scratch=${TMPDIR:-/tmp}/ccplugin-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" --lib="$here/.." "$here/ccplugin.rux" "$scratch/ccplugin" || {
  echo "FAIL build ccplugin"; exit 1; }
sh "$here/ref/build.sh" "$ftlc_src" "$ftlc" "$scratch/refhelpers" || { echo "FAIL build reference"; exit 1; }
cd "$here" || exit 1  # the scenarios name files relative to this directory
files="$*"
[ -n "$files" ] || files=$(ls "$here"/tests/*.scn)
pass=0; fail=0
for f in $files; do
  timeout 60 "$scratch/ccplugin" < "$f" > "$scratch/got" 2>/dev/null
  got=$?
  timeout 60 "$scratch/refhelpers" < "$f" > "$scratch/want" 2>/dev/null
  if [ "$got" -eq 0 ] && cmp -s "$scratch/got" "$scratch/want"; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL $f (status $got)"
    diff "$scratch/want" "$scratch/got" | head -20
  fi
done
echo "ccplugin: $pass same, $fail different"
[ "$fail" -eq 0 ]
