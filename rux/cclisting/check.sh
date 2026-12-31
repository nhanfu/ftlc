#!/bin/sh
# Tests of the listing program cclisting.rux against the reference listing (ref/listing.cpp, FTLC's own AsmListing).
# usage: check.sh [CASE.in...]   (default: every tests/cases/*.in)
# A case NAME.in gives on the program's stdout the lines of NAME.expected, with exit status 0; NAME.status (when
# present) gives another status (2: malformed, 3: not supported yet,
# 5: a second dump is missing; the stdout must then be empty).
# With REF=path/to/listing the reference is run again on each input and must give NAME.expected.
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/cclisting-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/cclisting.rux" "$scratch/cclisting" || { echo "FAIL build"; exit 1; }
ins="$*"
[ -n "$ins" ] || ins=$(ls "$here"/tests/cases/*.in)
pass=0; fail=0; unsup=0; cmpd=0
for inp in $ins; do
  name=${inp%.in}
  want=0
  [ -f "$name.status" ] && want=$(cat "$name.status")
  timeout 60 "$scratch/cclisting" < "$inp" > "$scratch/out" 2> "$scratch/err"
  got=$?
  ok=1
  [ "$got" -eq "$want" ] || ok=0
  if [ "$want" -eq 0 ]; then
    cmp -s "$scratch/out" "$name.expected" || ok=0
  else
    [ -s "$scratch/out" ] && ok=0
  fi
  if [ "$ok" -eq 1 ]; then
    pass=$((pass + 1))
    [ "$want" -eq 3 ] && unsup=$((unsup + 1))
  else
    fail=$((fail + 1)); echo "FAIL $inp (status $got, want $want)"; head -n 3 "$scratch/err"
  fi
  if [ -n "$REF" ] && [ "$want" -eq 0 ]; then
    timeout 60 "$REF" "$inp" > "$scratch/ref" 2>/dev/null
    cmp -s "$scratch/ref" "$name.expected" || { fail=$((fail + 1)); echo "REFERENCE DIFFERS $inp"; }
    cmpd=$((cmpd + 1))
  fi
done
echo "cclisting: $pass same ($unsup not supported yet, status 3; the others refused with their own status), $fail different, $cmpd compared with the reference"
[ "$fail" -eq 0 ]
