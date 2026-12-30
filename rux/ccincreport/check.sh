#!/bin/sh
# Tests of the Rux port increport.rux against FTLC's include report (ref/report.cpp, built from FTLC itself).
# usage: check.sh
#   tests/NAME.in          input (INPUT.md); its stdout must equal tests/NAME.expected, exit 0
#   tests/unsupported/...  inputs the port refuses: exit status must be NAME.status, stdout empty
#   tests/malformed/...    malformed inputs: exit status must be NAME.status, stdout empty
# The .expected files are the reference output (stderr of the reference harness).
# `REF=path/to/report-ref check.sh` also checks that the reference still gives them.
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/increport-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/increport.rux" "$scratch/increport" || { echo "FAIL build"; exit 1; }
pass=0; fail=0
for src in "$here"/tests/*.in; do
  [ -f "$src" ] || continue
  name=${src%.in}
  if timeout 60 "$scratch/increport" < "$src" > "$scratch/out" 2>"$scratch/err" && cmp -s "$scratch/out" "$name.expected"; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL $src"
  fi
  if [ -n "$REF" ]; then
    timeout 60 "$REF" < "$src" > /dev/null 2> "$scratch/ref"
    cmp -s "$scratch/ref" "$name.expected" || { fail=$((fail + 1)); echo "REFERENCE DIFFERS $src"; }
  fi
done
for src in "$here"/tests/unsupported/*.in "$here"/tests/malformed/*.in; do
  [ -f "$src" ] || continue
  name=${src%.in}
  timeout 60 "$scratch/increport" < "$src" > "$scratch/out" 2>"$scratch/err"
  rc=$?
  if [ "$rc" = "$(cat "$name.status")" ] && [ ! -s "$scratch/out" ]; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL $src (exit $rc)"
  fi
done
echo "increport: $pass same, $fail different"
[ "$fail" -eq 0 ]
