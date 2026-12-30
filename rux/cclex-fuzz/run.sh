#!/bin/sh
# Reruns every stored case of cases/ against the Rux lexer and reports each one.
#   NAME.cpp       the minimal input
#   NAME.expected  the reference output (FTLC's lexer, ref/dump.cpp), which the port must print
#   NAME.status    what the case showed when it was stored
# Prints PASS, DIFF (exit 0 but other output), RUXERR (other non-zero exit) or UNSUP (exit 3: declared unsupported)
# per case, then a summary. Exit 1 if any case is DIFF or RUXERR; UNSUP is reported but does not fail the run.
# usage: run.sh            env: RUL_LANG (builds the port with ruxc), or CCLEX=binary to use a built port;
#                          REFDUMP=binary (optional) also checks that the reference still gives the .expected files.
here=$(cd "$(dirname "$0")" && pwd)
scratch=${TMPDIR:-/tmp}/cclex-fuzz-run.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
if [ -z "$CCLEX" ]; then
  root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), or CCLEX to a built port}
  timeout 900 "$root/rux/build/ruxc" "$here/../cclex/cclex.rux" "$scratch/cclex" || { echo "FAIL build"; exit 1; }
  CCLEX="$scratch/cclex"
fi
pass=0; diff=0; ruxerr=0; unsup=0; refchg=0
for src in "$here"/cases/*.cpp; do
  name=${src%.cpp}
  exp="$name.expected"
  timeout 60 "$CCLEX" < "$src" > "$scratch/out" 2>/dev/null; rc=$?
  if [ $rc -eq 3 ]; then res=UNSUP; unsup=$((unsup + 1))
  elif [ $rc -ne 0 ]; then res=RUXERR; ruxerr=$((ruxerr + 1))
  elif cmp -s "$scratch/out" "$exp"; then res=PASS; pass=$((pass + 1))
  else res=DIFF; diff=$((diff + 1)); fi
  echo "$res $(basename "$name") [$(head -1 "$name.status" 2>/dev/null)]"
  if [ -n "$REFDUMP" ]; then
    timeout 60 "$REFDUMP" "$src" > "$scratch/ref" 2>/dev/null
    cmp -s "$scratch/ref" "$exp" || { refchg=$((refchg + 1)); echo "REFERENCE CHANGED $(basename "$name")"; }
  fi
done
echo "cases: $pass PASS, $diff DIFF, $ruxerr RUXERR, $unsup UNSUP, $refchg reference changed"
[ "$diff" -eq 0 ] && [ "$ruxerr" -eq 0 ] && [ "$refchg" -eq 0 ]
