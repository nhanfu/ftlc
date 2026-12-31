#!/bin/sh
# Runs cca64 on C programs: FTLC's IR -> cca64 -> aarch64 gcc (assemble and link) -> qemu, and compares exit status
# and stdout with the same program built by FTLC's own AArch64 back end.
#   IRREF=<reference tool> FTLC_A64=<FTLC cross compiler> [RUL_LANG=<rul-lang checkout>] sh rux/cca64/check.sh [-O0] [FILE.c...]
# See rux/cca64/README.md for how to build the two reference programs.
set -u
ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
cd "$ROOT" || exit 1
RUL_LANG=${RUL_LANG:-$ROOT/../rul-lang}
RUXC=$RUL_LANG/rux/build/ruxc
: "${IRREF:?set IRREF to the reference IR tool}" "${FTLC_A64:?set FTLC_A64 to the FTLC a64-linux compiler}"
CC=${CC_A64:-aarch64-linux-gnu-gcc}
RUN=${RUN_A64:-qemu-aarch64 -L /usr/aarch64-linux-gnu}
opt=-O0
case ${1:-} in -O*) opt=$1; shift ;; esac
[ $# -gt 0 ] || set -- rux/ccemit/tests/*.c

WORK=$(mktemp -d "${TMPDIR:-/tmp}/cca64-check.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT HUP INT TERM
"$RUXC" --lib="$ROOT/rux" rux/cca64/cca64.rux "$WORK/cca64" || { echo "cca64: build failed"; exit 1; }

passed=0
failed=0
skipped=0
for f in "$@"; do
  name=$(basename "$f" .c)
  # the reference first: a program FTLC cannot build for AArch64 is not a test of cca64
  if ! FTLC_NOCACHE=1 "$FTLC_A64" $opt "$f" -o "$WORK/$name.exp" >/dev/null 2>&1; then
    skipped=$((skipped + 1))
    echo "skip $name: FTLC does not build it for a64-linux"
    continue
  fi
  timeout 20 $RUN "$WORK/$name.exp" </dev/null >"$WORK/$name.want" 2>/dev/null
  want=$?
  why=
  if ! CCA64_IR=1 IRREF_FULL=1 "$IRREF" lvn "$f" --before $opt >"$WORK/$name.ir" 2>/dev/null; then
    why="no IR"
  elif ! "$WORK/cca64" <"$WORK/$name.ir" >"$WORK/$name.s" 2>/dev/null; then
    why="cca64 refused"
  elif ! "$CC" -no-pie "$WORK/$name.s" -o "$WORK/$name" 2>"$WORK/$name.as"; then
    why="assembler: $(grep -m1 Error "$WORK/$name.as")"
  else
    timeout 20 $RUN "$WORK/$name" </dev/null >"$WORK/$name.got" 2>/dev/null
    got=$?
    if [ "$got" -ne "$want" ]; then
      why="exit $got, expected $want"
    elif ! cmp -s "$WORK/$name.got" "$WORK/$name.want"; then
      why="stdout differs"
    fi
  fi
  if [ -z "$why" ]; then
    passed=$((passed + 1))
  else
    failed=$((failed + 1))
    echo "FAIL $name: $why"
  fi
done
echo "cca64 $opt: $passed passed, $failed failed, $skipped skipped"
[ "$failed" -eq 0 ]
