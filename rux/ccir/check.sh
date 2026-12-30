#!/bin/sh
# Tests of ccir.rux against IR printed by FTLC's --emit-ir (the reference is FTLC 0.4.28).
# usage: check.sh [FTLC_BINARY]
# The stored tests/*.O0.ir and tests/*.O3.ir files are the reference output for the C/C++ sources beside them.
# With FTLC_BINARY (or the FTLC environment variable) the reference is also run on every source at -O0 and -O3,
# and ccir's stdout is compared byte for byte with the reference output.
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
ftlc=${FTLC:-${1:-}}
scratch=${TMPDIR:-/tmp}/ccir-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/ccir.rux" "$scratch/ccir" || { echo "FAIL build"; exit 1; }
pass=0; fail=0; bytes=0; bad=0
for f in "$here"/tests/*.ir "$here"/tests/syntax/*.ir; do
  [ -f "$f" ] || continue
  timeout 60 "$scratch/ccir" < "$f" > "$scratch/out" 2>"$scratch/err"
  rc=$?
  if [ "$rc" -eq 0 ] && cmp -s "$scratch/out" "$f"; then
    pass=$((pass + 1))
    bytes=$((bytes + $(wc -c < "$f")))
  else
    fail=$((fail + 1)); echo "FAIL $f (status $rc)"
  fi
done
for f in "$here"/tests/bad/*.ir; do
  [ -f "$f" ] || continue
  timeout 60 "$scratch/ccir" < "$f" > "$scratch/out" 2>"$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ] && [ ! -s "$scratch/out" ]; then
    bad=$((bad + 1))
  else
    fail=$((fail + 1)); echo "FAIL reject $f (status $rc)"
  fi
done
live=0; live_bytes=0
if [ -n "$ftlc" ]; then
  for src in "$here"/tests/*.c "$here"/tests/*.cpp; do
    [ -f "$src" ] || continue
    base=${src%.*}
    for opt in O0 O3; do
      FTLC_NOCACHE=1 timeout 120 "$ftlc" --emit-ir "-$opt" "$src" > "$scratch/ref" 2>"$scratch/referr"
      rrc=$?
      if [ "$rrc" -ne 0 ]; then
        fail=$((fail + 1)); echo "REF FAIL $src -$opt (status $rrc)"; continue
      fi
      exp="$base.$opt.ir"
      if [ -f "$exp" ] && ! cmp -s "$exp" "$scratch/ref"; then
        fail=$((fail + 1)); echo "REFERENCE DIFFERS $exp"
      fi
      timeout 60 "$scratch/ccir" < "$scratch/ref" > "$scratch/out" 2>"$scratch/err"
      rc=$?
      if [ "$rc" -eq 0 ] && cmp -s "$scratch/out" "$scratch/ref"; then
        live=$((live + 1))
        live_bytes=$((live_bytes + $(wc -c < "$scratch/ref")))
      else
        fail=$((fail + 1)); echo "FAIL live $src -$opt (status $rc)"
      fi
    done
  done
fi
echo "ccir: $pass stored same ($bytes bytes), $bad rejected, $live live reference same ($live_bytes bytes), $fail different"
[ "$fail" -eq 0 ]
