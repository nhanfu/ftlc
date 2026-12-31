#!/bin/sh
# rux/ccsema/cpp/check.sh: check the C++ front end against FTLC on the runtime corpus.
#
# For every corpus/*.cpp: preprocess in C++ mode with rux/pp, translate with rux/ccsema/cpp/cpp.rux,
# compile the generated C with the ordinary Rux C driver, and compare stdout and exit status with
# FTLC. For unsupported/*.cpp the translator must exit 3 and print nothing.
#
# usage: check.sh
#   RUXC    the ruxc to build with (default /home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc)
#   FTLC    the FTLC reference binary (default the stage2 of the reference tree)
#   TMPDIR  a private scratch directory

here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/../.." && pwd)
root=$(cd "$rux/.." && pwd)
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
ftlc=${FTLC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2}
scratch=${TMPDIR:-/tmp}/ccpp-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT

timeout 900 "$ruxc" --lib="$rux" "$rux/pp/pp.rux" "$scratch/pp" > "$scratch/pp.build" 2>&1 || {
  echo "FAIL build pp"; cat "$scratch/pp.build"; exit 2; }
timeout 900 "$ruxc" --lib="$rux" "$rux/ccsema/cpp/cpp.rux" "$scratch/cpp" > "$scratch/cpp.build" 2>&1 || {
  echo "FAIL build cpp"; cat "$scratch/cpp.build"; exit 2; }

passed=0
failed=0
unsup=0

for f in "$here"/corpus/*.cpp; do
  [ -f "$f" ] || continue
  base=$(basename "$f" .cpp)
  timeout 60 "$scratch/pp" --predef "$rux/ccast/inc/predef-cpp.txt" \
    -I "$here/corpus" -I "$rux/ccast/inc" \
    -I /usr/include/x86_64-linux-gnu -I /usr/include "$f" > "$scratch/u.i" 2> "$scratch/pp.err"
  if [ $? -ne 0 ]; then
    echo "FAIL $base: pp"; head -c 200 "$scratch/pp.err"; echo
    failed=$((failed + 1)); continue
  fi
  timeout 60 "$scratch/cpp" < "$scratch/u.i" > "$scratch/gen.c" 2> "$scratch/cpp.err"
  rc=$?
  if [ "$rc" -ne 0 ]; then
    echo "FAIL $base: cpp status $rc (expected 0)"
    failed=$((failed + 1)); continue
  fi
  FTLC_RUX_BUILD="$scratch/drvbuild" RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast} \
    TMPDIR="$scratch" timeout 300 sh "$rux/ccdriver/ftlc-rux.sh" "$scratch/gen.c" \
    -o "$scratch/bin" -O0 > "$scratch/drv.log" 2>&1
  if [ $? -ne 0 ]; then
    echo "FAIL $base: Rux driver"
    head -c 300 "$scratch/drv.log"; echo
    failed=$((failed + 1)); continue
  fi
  timeout 30 "$scratch/bin" > "$scratch/got" 2>/dev/null
  got_rc=$?
  FTLC_NOCACHE=1 timeout 120 "$ftlc" -o "$scratch/ref" "$f" -O0 > "$scratch/ftlc.log" 2>&1
  if [ $? -ne 0 ]; then
    echo "FAIL $base: FTLC build"
    head -c 300 "$scratch/ftlc.log"; echo
    failed=$((failed + 1)); continue
  fi
  timeout 30 "$scratch/ref" > "$scratch/want" 2>/dev/null
  want_rc=$?
  if [ "$got_rc" -ne "$want_rc" ]; then
    echo "FAIL $base: exit $got_rc, expected $want_rc"
    failed=$((failed + 1)); continue
  fi
  if ! cmp -s "$scratch/got" "$scratch/want"; then
    echo "FAIL $base: stdout differs"
    diff "$scratch/want" "$scratch/got" | head
    failed=$((failed + 1)); continue
  fi
  passed=$((passed + 1))
  echo "ok $base (exit $got_rc)"
done

for f in "$here"/corpus/unsupported/*.cpp; do
  [ -f "$f" ] || continue
  base=$(basename "$f" .cpp)
  timeout 60 "$scratch/pp" --predef "$rux/ccast/inc/predef-cpp.txt" \
    -I "$rux/ccast/inc" -I /usr/include/x86_64-linux-gnu -I /usr/include "$f" > "$scratch/u.i" 2> "$scratch/pp.err"
  if [ $? -ne 0 ]; then
    echo "FAIL $base: pp"; failed=$((failed + 1)); continue
  fi
  timeout 60 "$scratch/cpp" < "$scratch/u.i" > "$scratch/gen.c" 2> "$scratch/cpp.err"
  rc=$?
  if [ "$rc" -ne 3 ] || [ -s "$scratch/gen.c" ]; then
    echo "FAIL $base: expected status 3 with no output, got status $rc ($(wc -c < "$scratch/gen.c") bytes)"
    failed=$((failed + 1)); continue
  fi
  unsup=$((unsup + 1))
  echo "rejected $base (exit 3)"
done

echo "cpp: $passed passed, $unsup rejected, $failed failed"
[ "$failed" -eq 0 ]
