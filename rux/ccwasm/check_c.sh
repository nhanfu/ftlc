#!/bin/sh
# check_c.sh: compile every C program under rux/ccdriver/tests through the Rux
# front end (c2wasm.sh + ccwasm), run it under node, and compare its stdout and
# exit status with the native FTLC build.
#
#   sh rux/ccwasm/check_c.sh [--wasm32]
#
# Environment: RUL_LANG, TMPDIR, FTLC (the native FTLC binary).
set -u
ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
cd "$ROOT" || exit 1
RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
FTLC=${FTLC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2}
export RUL_LANG TMPDIR
ARCH=
if [ "${1-}" = "--wasm32" ]; then ARCH=--wasm32; fi
WORK=$(mktemp -d "$TMPDIR/ccwasm-c.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT HUP INT TERM
pass=0
fail=0
for f in rux/ccdriver/tests/*.c rux/ccwasm/tests/c/*.c; do
  [ -e "$f" ] || continue
  b=$(basename "$f" .c)
  if ! timeout 60 sh rux/ccwasm/c2wasm.sh $ARCH -o "$WORK/$b.wasm" "$f" 2>"$WORK/$b.gen.err"; then
    echo "FAIL $b (ccwasm failed: $(head -c 120 "$WORK/$b.gen.err"))"
    fail=$((fail + 1))
    continue
  fi
  if ! FTLC_NOCACHE=1 timeout 30 "$FTLC" -o "$WORK/$b.native" "$f" >"$WORK/$b.nat.err" 2>&1; then
    echo "FAIL $b (native build failed)"
    fail=$((fail + 1))
    continue
  fi
  timeout 30 "$WORK/$b.native" >"$WORK/$b.want" 2>/dev/null
  want_rc=$?
  timeout 20 node rux/ccwasm/tests/run.mjs "$WORK/$b.wasm" "$want_rc" >"$WORK/$b.got" 2>"$WORK/$b.run.err"
  got_rc=$?
  if [ "$got_rc" -ne 0 ]; then
    echo "FAIL $b (node run: $(head -c 120 "$WORK/$b.run.err"))"
    fail=$((fail + 1))
  elif ! cmp -s "$WORK/$b.got" "$WORK/$b.want"; then
    echo "FAIL $b (stdout differs)"
    fail=$((fail + 1))
  else
    pass=$((pass + 1))
  fi
done
echo "ccwasm C corpus${ARCH:+ $ARCH}: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
