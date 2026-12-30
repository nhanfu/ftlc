#!/bin/sh
# Tests of the diagnostic renderer ccdiag.rux against FTLC's own render (ref/harness.cpp).
# usage: check.sh [TEST_DIR...]   (default: every directory of tests/)
# Each NAME.diag gives the stdout of ccdiag in NAME.expected (when it exits 0, the default) and its exit status in
# NAME.status when not 0; an optional NAME.err gives the expected stderr. With FTLC set to an FTLC source tree
# (default: the reference checkout) each case is also rendered by the reference harness and compared with the same
# expected output. Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
ftlc=${FTLC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base}
scratch=${TMPDIR:-/tmp}/ccdiag-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/ccdiag.rux" "$scratch/ccdiag" || { echo "FAIL build ccdiag"; exit 1; }
timeout 900 sh "$here/ref/build.sh" "$ftlc" "$scratch/refdiag" || { echo "FAIL build reference"; exit 1; }
dirs="$*"
[ -n "$dirs" ] || dirs=$(ls -d "$here"/tests/*/ 2>/dev/null)
pass=0; fail=0; cmpd=0
for d in $dirs; do
  for src in "$d"*.diag; do
    [ -f "$src" ] || continue
    name=${src%.diag}
    want=0
    [ -f "$name.status" ] && want=$(cat "$name.status")
    timeout 10 "$scratch/ccdiag" < "$src" > "$scratch/out" 2>"$scratch/err"
    got=$?
    ok=1
    [ "$got" -eq "$want" ] || ok=0
    if [ "$want" -eq 0 ]; then
      cmp -s "$scratch/out" "$name.expected" || ok=0
    else
      [ -s "$scratch/out" ] && ok=0
    fi
    if [ -f "$name.err" ]; then
      cmp -s "$scratch/err" "$name.err" || ok=0
    fi
    if [ "$ok" -eq 1 ]; then pass=$((pass + 1)); else fail=$((fail + 1)); echo "FAIL $src (status $got, want $want)"; fi
    if [ "$want" -eq 0 ]; then
      timeout 10 "$scratch/refdiag" < "$src" > "$scratch/ref" 2>/dev/null
      rr=$?
      cmpd=$((cmpd + 1))
      if [ $rr -ne 0 ]; then fail=$((fail + 1)); echo "REFERENCE FAILS $src ($rr)";
      elif ! cmp -s "$scratch/ref" "$name.expected"; then fail=$((fail + 1)); echo "REFERENCE DIFFERS $src"; fi
    fi
  done
done
echo "ccdiag: $pass same, $fail different, $cmpd compared with the reference"
[ "$fail" -eq 0 ]
