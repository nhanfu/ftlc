#!/bin/sh
# Tests of the Rux facts writer facts.rux against the reference (ref/facts_ref.cpp: FTLC's own src/driver/facts.cpp,
# unmodified, run on the records of the input). usage: check.sh
#   tests/NAME.in        the program's output must be exactly tests/NAME.expected (the reference's output)
#   tests/bad/NAME.in    the program must refuse the input with status 3
# With REF=path/to/facts_ref the reference is also run: it must still give the expected files, and refuse tests/bad
# with status 2. Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/facts-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/facts.rux" "$scratch/facts" || { echo "FAIL build"; exit 1; }
pass=0; fail=0
for src in "$here"/tests/*.in; do
  name=${src%.in}
  if timeout 60 "$scratch/facts" < "$src" > "$scratch/out" 2>/dev/null && cmp -s "$scratch/out" "$name.expected"; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL $src"
  fi
  if [ -n "$REF" ]; then
    timeout 60 "$REF" "$src" "$scratch/ref" 2>/dev/null || { fail=$((fail + 1)); echo "REFERENCE FAILED $src"; continue; }
    cmp -s "$scratch/ref" "$name.expected" || { fail=$((fail + 1)); echo "REFERENCE DIFFERS $src"; }
  fi
done
for src in "$here"/tests/bad/*.in; do
  timeout 60 "$scratch/facts" < "$src" > "$scratch/out" 2>/dev/null
  rc=$?
  if [ "$rc" -eq 3 ]; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL (status $rc, want 3) $src"
  fi
  if [ -n "$REF" ]; then
    timeout 60 "$REF" "$src" "$scratch/ref" 2>/dev/null
    rc=$?
    if [ "$rc" -ne 2 ]; then fail=$((fail + 1)); echo "REFERENCE ACCEPTS OR FAILS OTHERWISE (status $rc, want 2) $src"; fi
  fi
done
echo "facts: $pass same, $fail different"
[ "$fail" -eq 0 ]
