#!/bin/sh
# Tests of locals.rux, the slot sharing of FTLC's WebAssembly back end, against the reference harness
# (ref/harness.cpp: FTLC's own share_locals, run on the same function).
#
# usage: [REF=path/to/harness] [SEEDS=n] check.sh [TEST_DIR...]
#   Each NAME.in of a test directory (default: every directory of tests/) gives the output of locals in NAME.expected when
#   the exit status is 0; a NAME.status file gives the other exit status (the stdout is then empty).
#   With REF, the reference is also run on each NAME.in: its status must be the same, and its output must be NAME.expected.
#   With REF, the seeds 1 .. SEEDS (default 200) of ref/gen.cpp are also compared with the reference, status and output.
#   Without REF, the seeded inputs are not compared, and the check says so.
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/cclocals-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/locals.rux" "$scratch/locals" || { echo "FAIL build"; exit 1; }
g++ -std=c++23 -O1 -Wall -Wextra -o "$scratch/gen" "$here/ref/gen.cpp" || { echo "FAIL build gen"; exit 1; }
dirs="$*"
[ -n "$dirs" ] || dirs=$(ls -d "$here"/tests/*/)
pass=0; fail=0; refcmp=0; refbad=0
for d in $dirs; do
  for src in "$d"*.in; do
    [ -f "$src" ] || continue
    name=${src%.in}
    want=0
    [ -f "$name.status" ] && want=$(cat "$name.status")
    timeout 60 "$scratch/locals" < "$src" > "$scratch/out" 2> "$scratch/err"
    got=$?
    ok=1
    [ "$got" -eq "$want" ] || ok=0
    if [ "$want" -eq 0 ]; then cmp -s "$scratch/out" "$name.expected" || ok=0; else [ -s "$scratch/out" ] && ok=0; fi
    if [ "$ok" -eq 1 ]; then pass=$((pass + 1)); else fail=$((fail + 1)); echo "FAIL $src (status $got, want $want)"; fi
    if [ -n "$REF" ]; then
      timeout 60 "$REF" < "$src" > "$scratch/ref" 2> /dev/null
      rr=$?
      refcmp=$((refcmp + 1))
      if [ "$rr" -ne "$want" ]; then refbad=$((refbad + 1)); echo "REFERENCE STATUS $rr, want $want: $src"; fi
      if [ "$want" -eq 0 ] && ! cmp -s "$scratch/ref" "$name.expected"; then refbad=$((refbad + 1)); echo "REFERENCE DIFFERS $src"; fi
    fi
  done
done
echo "hand: $pass same, $fail different"

seeds_same=0; seeds_diff=0; seeds_refused=0
if [ -n "$REF" ]; then
  n=${SEEDS:-200}
  s=1
  while [ "$s" -le "$n" ]; do
    "$scratch/gen" "$s" > "$scratch/in" || { echo "FAIL gen $s"; exit 1; }
    timeout 60 "$REF" < "$scratch/in" > "$scratch/ref" 2> /dev/null; rr=$?
    timeout 60 "$scratch/locals" < "$scratch/in" > "$scratch/out" 2> /dev/null; got=$?
    if [ "$rr" -ne 0 ]; then
      if [ "$rr" -eq "$got" ]; then seeds_refused=$((seeds_refused + 1)); else seeds_diff=$((seeds_diff + 1)); echo "SEED $s: reference status $rr, locals $got"; fi
    elif [ "$got" -eq 0 ] && cmp -s "$scratch/ref" "$scratch/out"; then
      seeds_same=$((seeds_same + 1))
    else
      seeds_diff=$((seeds_diff + 1)); echo "SEED $s: DIFFERENT (locals status $got)"
    fi
    s=$((s + 1))
  done
  echo "seeded 1..$n against FTLC: $seeds_same same, $seeds_diff different, $seeds_refused refused by both"
else
  echo "seeded inputs not compared: REF is not set (point it at the built ref/harness)"
fi
echo "cclocals: $pass hand tests same, $fail different; reference: $refcmp hand cases run, $refbad disagree; seeds: $seeds_same same, $seeds_diff different"
[ "$fail" -eq 0 ] && [ "$refbad" -eq 0 ] && [ "$seeds_diff" -eq 0 ]
