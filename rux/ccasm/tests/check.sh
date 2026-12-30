#!/bin/sh
# Tests of the assembler ccasm.rux. usage: check.sh [TEST_DIR...]   (default: every directory of tests/)
# Each NAME.s in a test directory gives the stdout of ccasm in NAME.expected (when it exits 0) and its exit status
# in NAME.status (default 0; the stdout must then be empty). With REF=path/to/refasm the bytes of each file that
# has no .data directive are also compared with FTLC's own assembler (tests/ref/harness.cpp, built against the
# FTLC sources, see the top of harness.cpp); a file that FTLC rejects is not compared.
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")/.." && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/ccasm-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/ccasm.rux" "$scratch/ccasm" || { echo "FAIL build"; exit 1; }
dirs="$*"
[ -n "$dirs" ] || dirs=$(ls -d "$here"/tests/*/)
pass=0; fail=0; cmpd=0; refrej=0
for d in $dirs; do
  for src in "$d"*.s; do
    [ -f "$src" ] || continue
    name=${src%.s}
    want=0
    [ -f "$name.status" ] && want=$(cat "$name.status")
    timeout 10 "$scratch/ccasm" < "$src" > "$scratch/out" 2>"$scratch/err"
    got=$?
    ok=1
    if [ "$got" -ne "$want" ]; then ok=0; fi
    if [ "$want" -eq 0 ]; then
      cmp -s "$scratch/out" "$name.expected" || ok=0
    else
      [ -s "$scratch/out" ] && ok=0
    fi
    if [ "$ok" -eq 1 ]; then pass=$((pass + 1)); else fail=$((fail + 1)); echo "FAIL $src (status $got, want $want)"; fi
    if [ -n "$REF" ] && [ "$want" -eq 2 ]; then
      timeout 10 "$REF" < "$src" > "$scratch/ref" 2>/dev/null
      if grep -q '^err 1 ' "$scratch/ref"; then refrej=$((refrej + 1)); else echo "NOT REJECTED BY FTLC $src"; fail=$((fail + 1)); fi
    fi
    if [ -n "$REF" ] && [ "$want" -eq 0 ] && ! grep -q '^\(\.data\|[[:space:]]*\.section[[:space:]]*\.data\)' "$src"; then
      timeout 10 "$REF" < "$src" > "$scratch/ref" 2>/dev/null
      if grep -q '^err 0 ' "$scratch/ref"; then
        refb=$(grep '^bytes ' "$scratch/ref" | cut -d' ' -f2)
        ccb=$(grep '^section \.text ' "$scratch/out" -A1 | grep '^bytes' | cut -d' ' -f2)
        cmpd=$((cmpd + 1))
        [ "$refb" = "$ccb" ] || { fail=$((fail + 1)); echo "REFERENCE DIFFERS $src"; }
      fi
    fi
  done
done
echo "ccasm: $pass same, $fail different, $cmpd compared byte for byte with FTLC, $refrej refusals also refused by FTLC"
[ "$fail" -eq 0 ]
