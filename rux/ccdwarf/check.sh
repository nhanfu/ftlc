#!/bin/sh
# Tests of the DWARF section writer ccdwarf.rux against the reference (ref/dwarf_ref.cpp: FTLC's own src/os/dwarf.cpp,
# unmodified, run on the same records). usage: check.sh
#   tests/cases/NAME.in    the program's output must be exactly tests/cases/NAME.expected, with status 0
#   tests/bad/NAME.in      the program must refuse the input with status 2 and write nothing on stdout
# RUL_LANG is the Rux checkout, built. The reference is run too when it is available: with FTLC=path/to/ftlc (an FTLC
# source tree with its generated files in build/gen) it is built first, which takes some minutes, and with
# REF=path/to/dwarf_ref a built one is used. It must give the expected files and refuse tests/bad with status 2, and
# FUZZ random inputs (500 by default, 0 for none) are compared.
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/ccdwarf-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/ccdwarf.rux" "$scratch/ccdwarf" || { echo "FAIL build"; exit 1; }
if [ -z "$REF" ] && [ -n "$FTLC" ]; then
  REF=$scratch/dwarf_ref
  "$here/ref/build.sh" "$FTLC" "$REF" || { echo "FAIL reference build"; exit 1; }
fi
pass=0; refused=0; fail=0; cmpd=0
for src in "$here"/tests/cases/*.in; do
  name=${src%.in}
  timeout 60 "$scratch/ccdwarf" < "$src" > "$scratch/out" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 0 ] && cmp -s "$scratch/out" "$name.expected"; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL (status $rc) $src"; head -n 3 "$scratch/err"
  fi
  if [ -n "$REF" ]; then
    cmpd=$((cmpd + 1))
    timeout 60 "$REF" "$src" "$scratch/ref" 2> /dev/null && cmp -s "$scratch/ref" "$name.expected" ||
      { fail=$((fail + 1)); echo "REFERENCE DIFFERS $src"; }
  fi
done
for src in "$here"/tests/bad/*.in; do
  timeout 60 "$scratch/ccdwarf" < "$src" > "$scratch/out" 2> /dev/null
  rc=$?
  if [ "$rc" -eq 2 ] && [ ! -s "$scratch/out" ]; then
    refused=$((refused + 1))
  else
    fail=$((fail + 1)); echo "FAIL (status $rc, want 2) $src"
  fi
  if [ -n "$REF" ]; then
    cmpd=$((cmpd + 1))
    timeout 60 "$REF" "$src" "$scratch/ref" 2> /dev/null
    rc=$?
    [ "$rc" -eq 2 ] || { fail=$((fail + 1)); echo "REFERENCE ACCEPTS OR FAILS OTHERWISE (status $rc, want 2) $src"; }
  fi
done
if [ -n "$REF" ] && [ "${FUZZ:-500}" -gt 0 ]; then
  python3 "$here/tests/fuzz.py" "$scratch/ccdwarf" "$REF" "${FUZZ:-500}" "${SEED:-1}" || fail=$((fail + 1))
fi
echo "ccdwarf: $pass same, $refused refused as they must be, $fail different, $cmpd run with the reference"
[ "$fail" -eq 0 ]
