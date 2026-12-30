#!/bin/sh
# Tests of the Rux expression parser expr.rux against the reference trees (ref/gen.sh, FTLC's own parser).
# usage: check.sh
# Each tests/NAME.expr must give exactly tests/NAME.expected. Each tests/unsupported/NAME.expr must end the program
# with status 3 and print nothing. `REF=path/to/refdump check.sh` also checks that the reference still gives the
# .expected files. Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/expr-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" --lib="$here/../.." "$here/expr.rux" "$scratch/expr" || { echo "FAIL build"; exit 1; }
pass=0; fail=0
for src in "$here"/tests/*.expr; do
  name=${src%.expr}
  if timeout 20 "$scratch/expr" < "$src" > "$scratch/out" 2>/dev/null && cmp -s "$scratch/out" "$name.expected"; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL $src"
  fi
  if [ -n "$REF" ]; then
    sh "$here/../ref/gen.sh" "$REF" "$src" > "$scratch/ref" 2>/dev/null
    cmp -s "$scratch/ref" "$name.expected" || { fail=$((fail + 1)); echo "REFERENCE DIFFERS $src"; }
  fi
done
for src in "$here"/tests/unsupported/*.expr; do
  timeout 20 "$scratch/expr" < "$src" > "$scratch/out" 2>/dev/null
  st=$?
  if [ "$st" -eq 3 ] && [ ! -s "$scratch/out" ]; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL (want status 3, no output) $src: status $st"
  fi
done
echo "expr: $pass same, $fail different"
[ "$fail" -eq 0 ]
