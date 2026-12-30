#!/bin/sh
# Tests of the formatter ccformat.rux against FTLC's own fmt_emit (ref/harness.cpp, built with ref/build.sh).
# usage: check.sh [TEST_DIR...]   (default: every directory of tests/)
# Each NAME.in of a test directory is a list of cases (see ccformat.rux). Its stdout must be NAME.expected when its
# exit status (NAME.status, default 0) is 0, and empty otherwise. With REF=path/to/refformat, every NAME.in of status 0
# is also run through FTLC's formatter and its output must equal NAME.expected (this checks the expectations against
# FTLC; the cases FTLC refuses at compile time, and the cases of other statuses, are not run there).
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/ccformat-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/ccformat.rux" "$scratch/ccformat" || { echo "FAIL build"; exit 1; }
dirs="$*"
[ -n "$dirs" ] || dirs=$(ls -d "$here"/tests/*/)
pass=0; fail=0; cmpd=0; refrun=0
for d in $dirs; do
  for src in "$d"*.in; do
    [ -f "$src" ] || continue
    name=${src%.in}
    want=0
    [ -f "$name.status" ] && want=$(cat "$name.status")
    timeout 60 "$scratch/ccformat" < "$src" > "$scratch/out" 2>"$scratch/err"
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
    else
      fail=$((fail + 1)); echo "FAIL $src (status $got, want $want)"; head -3 "$scratch/err"
    fi
    if [ -n "$REF" ] && [ "$want" -eq 0 ]; then
      refrun=$((refrun + 1))
      if timeout 60 "$REF" < "$src" > "$scratch/ref" 2>/dev/null && cmp -s "$scratch/ref" "$name.expected"; then
        cmpd=$((cmpd + 1))
      else
        fail=$((fail + 1)); echo "REFERENCE DIFFERS $src"
      fi
    fi
  done
done
echo "ccformat: $pass same, $fail different, $cmpd of $refrun accepted files equal to FTLC's fmt_emit"
[ "$fail" -eq 0 ]
