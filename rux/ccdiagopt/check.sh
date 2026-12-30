#!/bin/sh
# Tests of the diagnostic option state dump ccdiagopt.rux.
# usage: check.sh
# env:   RUL_LANG=/path/to/rul-lang (built with bash rux/bootstrap.sh)
#        REF=/path/to/refdump   the reference (ref/dump.cpp built by ref/build.sh); when set, every
#                               case is also compared byte for byte with the reference and with the
#                               recorded hashes in tests/expected
#        FTLC_SRC=/path/to/ftlc when REF is unset, build the reference into the scratch directory
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/ccdiagopt-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/ccdiagopt.rux" "$scratch/ccdiagopt" || { echo "FAIL build"; exit 1; }
if [ -z "$REF" ] && [ -n "$FTLC_SRC" ]; then
  timeout 900 sh "$here/ref/build.sh" "$FTLC_SRC" "$scratch/refdump" || { echo "FAIL reference build"; exit 1; }
  REF="$scratch/refdump"
fi
expected="$here/tests/expected"
pass=0; fail=0; cmpd=0
for af in "$here"/tests/cases/*.args; do
  [ -f "$af" ] || continue
  name=$(basename "$af" .args)
  set --
  while IFS= read -r a || [ -n "$a" ]; do
    set -- "$@" "$a"
  done < "$af"
  line=$(grep "^$name " "$expected")
  want_status=$(printf '%s\n' "$line" | cut -d' ' -f2)
  want_out=$(printf '%s\n' "$line" | cut -d' ' -f3)
  want_err=$(printf '%s\n' "$line" | cut -d' ' -f4)
  timeout 20 "$scratch/ccdiagopt" "$@" > "$scratch/out" 2> "$scratch/err"
  got=$?
  got_out=$(sha256sum "$scratch/out" | cut -d' ' -f1)
  got_err=$(sha256sum "$scratch/err" | cut -d' ' -f1)
  ok=1
  [ "$got" = "$want_status" ] || ok=0
  [ "$got_out" = "$want_out" ] || ok=0
  [ "$got_err" = "$want_err" ] || ok=0
  if [ "$ok" -eq 1 ]; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1))
    echo "FAIL $name (status $got, want $want_status)"
  fi
  if [ -n "$REF" ]; then
    timeout 20 "$REF" "$@" > "$scratch/refout" 2> "$scratch/referr"
    refstatus=$?
    cmpd=$((cmpd + 1))
    if [ "$refstatus" -ne "$want_status" ] || ! cmp -s "$scratch/refout" "$scratch/out" || ! cmp -s "$scratch/referr" "$scratch/err"; then
      fail=$((fail + 1))
      echo "REFERENCE DIFFERS $name (status $refstatus against $got)"
    fi
  fi
done
# Options outside this port's scope must end with status 3, print nothing on stdout, and name the option.
unsup=0
for a in "-Wl,foo" "-Wa,foo" "-Wp,-Dx" "-ofoo" "-Dfoo" "-I/inc" "--help" "--version" "-ferr"; do
  timeout 20 "$scratch/ccdiagopt" "$a" > "$scratch/out" 2> "$scratch/err"
  got=$?
  if [ "$got" -eq 3 ] && [ ! -s "$scratch/out" ] && grep -q "unsupported option" "$scratch/err"; then
    unsup=$((unsup + 1))
  else
    fail=$((fail + 1))
    echo "FAIL unsupported $a (status $got)"
  fi
done
# A missing -x argument is the real driver's error, which the reference with its dummy input cannot show.
timeout 20 "$scratch/ccdiagopt" -x > "$scratch/out" 2> "$scratch/err"
got=$?
if [ "$got" -eq 2 ] && [ ! -s "$scratch/out" ] && grep -q "missing argument" "$scratch/err"; then
  unsup=$((unsup + 1))
else
  fail=$((fail + 1))
  echo "FAIL missing -x argument (status $got)"
fi
echo "ccdiagopt: $pass same, $fail different, $cmpd compared byte for byte with the reference, $unsup unsupported checks"
[ "$fail" -eq 0 ]
