#!/bin/sh
# Tests of the Rux program cchash.rux against FTLC's own hashes (ref/hashref.cpp, FTLC's sha256_hex and hash128).
# usage: check.sh FTLC_SRC_TREE
# For each input of tests/gen.py (empty, block boundaries, the 65536 byte read boundary, large, seeded random, and the
# NIST vectors) the program's two lines must equal the reference's, and its sha256 line must equal Python's hashlib.
# The input is also given through a pipe, so the reads are short. Scratch files go to $TMPDIR (set it to a private
# directory). Needs RUL_LANG, the Rux checkout (rul-lang) built with bash rux/bootstrap.sh.
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
ftlc=${1:?usage: check.sh FTLC_SRC_TREE}
scratch=${TMPDIR:-/tmp}/cchash-check.$$
mkdir -p "$scratch/in" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/cchash.rux" "$scratch/cchash" || { echo "FAIL build of cchash.rux"; exit 1; }
timeout 600 sh "$here/ref/build.sh" "$ftlc" "$scratch/hashref" || { echo "FAIL build of the reference"; exit 1; }
n=$(timeout 300 python3 -I "$here/tests/gen.py" "$scratch/in") || { echo "FAIL generating the inputs"; exit 1; }
pass=0; fail=0
for src in "$scratch"/in/*.in; do
  name=${src%.in}
  ok=1
  timeout 600 "$scratch/cchash" < "$src" > "$name.out" 2>"$name.err"; st=$?
  timeout 600 "$scratch/hashref" < "$src" > "$name.ref" 2>"$name.rerr"; rst=$?
  if [ "$rst" -ne 0 ]; then echo "REFERENCE FAILED $(basename "$name") (status $rst)"; ok=0; fi
  if [ "$st" -ne 0 ] || ! cmp -s "$name.out" "$name.ref"; then echo "FAIL $(basename "$name") (status $st)"; ok=0; fi
  if ! grep -qx "sha256 $(cat "$name.sha256")" "$name.out"; then echo "FAIL hashlib sha256 $(basename "$name")"; ok=0; fi
  timeout 600 sh -c "cat '$src' | '$scratch/cchash'" > "$name.pipe" 2>/dev/null
  if ! cmp -s "$name.pipe" "$name.out"; then echo "FAIL pipe $(basename "$name")"; ok=0; fi
  if [ "$ok" -eq 1 ]; then pass=$((pass + 1)); else fail=$((fail + 1)); fi
done
echo "cchash: $pass same, $fail different (of $n inputs; each run as a file and as a pipe)"
[ "$fail" -eq 0 ]
