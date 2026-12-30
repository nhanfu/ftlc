#!/bin/sh
set -u

ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
cd "$ROOT" || exit 1

RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
LOWER=/home/nhanjs/projects/ftlc-oc/_run/lower-ref
FULL=/home/nhanjs/projects/ftlc-oc/_run/irpass-ref
FTLC=/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2
RUXC=$RUL_LANG/rux/build/ruxc

WORK=$(mktemp -d "$TMPDIR/ccemit-check.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT HUP INT TERM

passed=0
failed=0

if ! "$RUXC" --lib="$ROOT/rux" rux/ccemit/ccemit.rux "$WORK/ccemit"; then
  echo "ccemit: build failed"
  echo "ccemit: 0 passed, 1 failed"
  exit 1
fi

if ! "$RUXC" --lib="$ROOT/rux" rux/pp/pp.rux "$WORK/pp"; then
  echo "ccemit: pp build failed"
  echo "ccemit: 0 passed, 1 failed"
  exit 1
fi

if ! "$RUXC" --lib="$ROOT/rux" rux/ccdriver/meta.rux "$WORK/meta"; then
  echo "ccemit: meta build failed"
  echo "ccemit: 0 passed, 1 failed"
  exit 1
fi

if ! as -o "$WORK/start.o" rux/ccemit/start.s; then
  echo "ccemit: start.s failed to assemble"
  echo "ccemit: 0 passed, 1 failed"
  exit 1
fi

for f in rux/ccemit/tests/*.c; do
  [ -e "$f" ] || continue
  base=$(basename "$f" .c)
  for opt in -O0 -O1; do
    name="$base"
    flag=""
    if [ "$opt" = "-O1" ]; then
      name="$base-O1"
      flag="--regalloc"
    fi
    ok=1
    why=""

    "$LOWER" "$f" > "$WORK/$name.ir" 2>"$WORK/$name.lower.err"
    rc=$?
    if [ "$rc" -ne 0 ]; then
      ok=0
      why="lower-ref exited $rc"
    fi

    if [ "$ok" -eq 1 ]; then
      if "$WORK/pp" --predef "$ROOT/rux/ccast/inc/predef-c.txt" -I "$(dirname "$f")" -I "$ROOT/rux/ccast/inc" -I /usr/include/x86_64-linux-gnu -I /usr/include "$f" > "$WORK/$base.i" 2>"$WORK/$name.pp.err" &&
         sed '/^#/d' "$WORK/$base.i" > "$WORK/$base.c" 2>"$WORK/$name.sed.err" &&
         "$WORK/meta" < "$WORK/$base.c" > "$WORK/$name.meta" 2>"$WORK/$name.meta.err"; then
        cat "$WORK/$name.meta" "$WORK/$name.ir" > "$WORK/$name.comb.ir"
      else
        IRREF_FULL=1 "$FULL" lvn "$f" --before > "$WORK/$name.full" 2>"$WORK/$name.full.err"
        frc=$?
        if [ "$frc" -eq 0 ]; then
          grep '^;' "$WORK/$name.full" > "$WORK/$name.meta" 2>/dev/null
          cat "$WORK/$name.meta" "$WORK/$name.ir" > "$WORK/$name.comb.ir"
        else
          cp "$WORK/$name.ir" "$WORK/$name.comb.ir"
        fi
      fi
      "$WORK/ccemit" $flag < "$WORK/$name.comb.ir" > "$WORK/$name.s" 2>"$WORK/$name.emit.err"
      rc=$?
      if [ "$rc" -ne 0 ]; then
        ok=0
        why="ccemit exited $rc"
      fi
    fi

    if [ "$ok" -eq 1 ]; then
      as -o "$WORK/$name.o" "$WORK/$name.s" 2>"$WORK/$name.as.err"
      rc=$?
      if [ "$rc" -ne 0 ]; then
        ok=0
        why="as exited $rc"
      fi
    fi

    if [ "$ok" -eq 1 ]; then
      ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$WORK/$name" "$WORK/start.o" "$WORK/$name.o" -lc 2>"$WORK/$name.ld.err"
      rc=$?
      if [ "$rc" -ne 0 ]; then
        ok=0
        why="ld exited $rc"
      fi
    fi

    got=""
    if [ "$ok" -eq 1 ]; then
      "$WORK/$name" > "$WORK/$name.got" 2>"$WORK/$name.run.err"
      got=$?
    fi

    want=""
    if [ "$ok" -eq 1 ]; then
      FTLC_NOCACHE=1 "$FTLC" -o "$WORK/$name.exp" "$f" >/dev/null 2>"$WORK/$name.ftlc.err"
      rc=$?
      if [ "$rc" -ne 0 ]; then
        ok=0
        why="ftlc expected build exited $rc"
      else
        "$WORK/$name.exp" > "$WORK/$name.want" 2>"$WORK/$name.exp.err"
        want=$?
      fi
    fi

    if [ "$ok" -eq 1 ] && [ "$got" -ne "$want" ]; then
      ok=0
      why="exit $got, expected $want"
    fi

    if [ "$ok" -eq 1 ] && ! cmp -s "$WORK/$name.got" "$WORK/$name.want"; then
      ok=0
      why="stdout differs"
    fi

    if [ "$ok" -eq 1 ]; then
      passed=$((passed + 1))
      echo "ok $name ($got)"
    else
      failed=$((failed + 1))
      echo "FAIL $name: $why"
    fi
  done
done

echo "ccemit: $passed passed, $failed failed"
[ "$failed" -eq 0 ] || exit 1
exit 0
