#!/bin/sh
# Tests of the Rux lexer cclex.rux against the reference token dump (ref/dump.cpp, FTLC's own lexer).
# usage: check.sh [TEST_DIR...]   (default: every directory of tests/)
# Each NAME.cpp in a test directory must give exactly the lines of NAME.expected.
# The .expected files are the reference output; `REF=path/to/refdump check.sh` also checks that the reference
# still gives them. Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/cclex-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/cclex.rux" "$scratch/cclex" || { echo "FAIL build"; exit 1; }
dirs="$*"
[ -n "$dirs" ] || dirs=$(ls -d "$here"/tests/*/)
pass=0; fail=0
for d in $dirs; do
  for src in "$d"*.cpp; do
    [ -f "$src" ] || continue
    name=${src%.cpp}
    exp="$name.expected"
    if timeout 60 "$scratch/cclex" < "$src" > "$scratch/out" 2>"$scratch/err" && cmp -s "$scratch/out" "$exp"; then
      pass=$((pass + 1))
    else
      fail=$((fail + 1)); echo "FAIL $src"
    fi
    if [ -n "$REF" ]; then
      timeout 60 "$REF" "$src" > "$scratch/ref" 2>/dev/null
      cmp -s "$scratch/ref" "$exp" || { fail=$((fail + 1)); echo "REFERENCE DIFFERS $src"; }
    fi
  done
done
echo "cclex: $pass same, $fail different"
[ "$fail" -eq 0 ]
