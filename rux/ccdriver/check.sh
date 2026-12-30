#!/bin/sh
# check.sh: compile every rux/ccdriver/tests/*.c with ftlc-rux.sh and with FTLC
# at -O0 and -O1, compare exit status and stdout, and exit 1 on any failure.

set -u

ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
cd "$ROOT" || exit 1

RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
export RUL_LANG TMPDIR

FTLC=/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2
DRIVER=rux/ccdriver/ftlc-rux.sh

mkdir -p "$TMPDIR" || exit 1
WORK=$(mktemp -d "$TMPDIR/ccdriver-check.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT HUP INT TERM

passed=0
failed=0

for f in rux/ccdriver/tests/*.c; do
  [ -e "$f" ] || continue
  base=$(basename "$f" .c)
  for opt in -O0 -O1; do
    name="$base$opt"
    ok=1
    why=""

    sh "$DRIVER" "$f" -o "$WORK/$name" "$opt" > "$WORK/$name.driver.log" 2>&1
    drc=$?
    if [ "$drc" -ne 0 ]; then
      ok=0
      why="driver exited $drc: $(head -c 200 "$WORK/$name.driver.log")"
    fi

    got_rc=""
    want_rc=""

    if [ "$ok" -eq 1 ]; then
      "$WORK/$name" > "$WORK/$name.got" 2> "$WORK/$name.got.err"
      got_rc=$?
    fi

    if [ "$ok" -eq 1 ]; then
      FTLC_NOCACHE=1 "$FTLC" -o "$WORK/$name.exp" "$f" "$opt" > "$WORK/$name.ftlc.log" 2>&1
      drc=$?
      if [ "$drc" -ne 0 ]; then
        ok=0
        why="ftlc expected build exited $drc: $(head -c 200 "$WORK/$name.ftlc.log")"
      else
        "$WORK/$name.exp" > "$WORK/$name.want" 2> "$WORK/$name.want.err"
        want_rc=$?
      fi
    fi

    if [ "$ok" -eq 1 ] && [ "$got_rc" -ne "$want_rc" ]; then
      ok=0
      why="exit $got_rc, expected $want_rc"
    fi

    if [ "$ok" -eq 1 ] && ! cmp -s "$WORK/$name.got" "$WORK/$name.want"; then
      ok=0
      why="stdout differs"
    fi

    if [ "$ok" -eq 1 ]; then
      passed=$((passed + 1))
      echo "ok $name (exit $got_rc)"
    else
      failed=$((failed + 1))
      echo "FAIL $name: $why"
    fi
  done
done

echo "ccdriver: $passed passed, $failed failed"
[ "$failed" -eq 0 ] || exit 1
exit 0
