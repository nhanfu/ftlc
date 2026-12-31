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
  for opt in -O0 -O1 -O2; do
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


# multi-file projects under tests/<name>/ with optional inc/ directory
for dir in rux/ccdriver/tests/*/; do
  [ -d "$dir" ] || continue
  [ -f "$dir/main.c" ] || continue
  base=$(basename "$dir")
  set --
  for src in "$dir"*.c; do
    [ -e "$src" ] || continue
    set -- "$@" "$src"
  done
  for opt in -O0 -O1 -O2; do
    name="${base}${opt}"
    ok=1
    why=""
    want_rc=""
    want_file="$WORK/$name.want"

    sh "$DRIVER" "$opt" -I "${dir}inc" -o "$WORK/$name" "$@" > "$WORK/$name.driver.log" 2>&1
    drc=$?
    if [ "$drc" -ne 0 ]; then
      ok=0
      why="driver exited $drc: $(head -c 200 "$WORK/$name.driver.log")"
    fi

    if [ "$ok" -eq 1 ]; then
      "$WORK/$name" > "$WORK/$name.got" 2> "$WORK/$name.got.err"
      got_rc=$?
      FTLC_NOCACHE=1 "$FTLC" "$opt" -I "${dir}inc" -o "$WORK/$name.exp" "$@" > "$WORK/$name.ftlc.log" 2>&1
      drc=$?
      if [ "$drc" -ne 0 ]; then
        ok=0
        why="ftlc expected build exited $drc: $(head -c 200 "$WORK/$name.ftlc.log")"
      else
        "$WORK/$name.exp" > "$want_file" 2> "$WORK/$name.want.err"
        want_rc=$?
      fi
      if [ "$ok" -eq 1 ] && [ "$got_rc" -ne "$want_rc" ]; then
        ok=0
        why="exit $got_rc, expected $want_rc"
      fi
      if [ "$ok" -eq 1 ] && ! cmp -s "$WORK/$name.got" "$want_file"; then
        ok=0
        why="stdout differs"
      fi
    fi

    if [ "$ok" -eq 1 ]; then
      objdir="$WORK/$name.obj"
      mkdir -p "$objdir" || ok=0
      i=0
      mainobj=
      for src in "$@"; do
        i=$((i + 1))
        sh "$DRIVER" "$opt" -I "${dir}inc" -c "$src" -o "$objdir/$i.o" >> "$WORK/$name.driver.log" 2>&1 || ok=0
        case ${src##*/} in main.c) mainobj="$objdir/$i.o" ;; esac
      done
      if [ "$ok" -eq 1 ]; then
        sh "$DRIVER" "$opt" -o "$WORK/$name.objs" "$objdir"/*.o >> "$WORK/$name.driver.log" 2>&1 || ok=0
        if [ "$ok" -eq 1 ]; then
          "$WORK/$name.objs" > "$WORK/$name.obj.got" 2>/dev/null
          got_rc=$?
          if [ "$got_rc" -ne "$want_rc" ] || ! cmp -s "$WORK/$name.obj.got" "$want_file"; then
            ok=0
            why="-c object link output differs"
          fi
        else
          why="-c object link build failed"
        fi
      else
        why="-c compile failed"
      fi
    fi

    if [ "$ok" -eq 1 ]; then
      sdir="$WORK/$name.s"
      mkdir -p "$sdir" || ok=0
      i=0
      for src in "$@"; do
        i=$((i + 1))
        sh "$DRIVER" "$opt" -I "${dir}inc" -S "$src" -o "$sdir/$i.s" >> "$WORK/$name.driver.log" 2>&1 || ok=0
      done
      if [ "$ok" -eq 1 ]; then
        sh "$DRIVER" "$opt" -o "$WORK/$name.sbin" "$sdir"/*.s >> "$WORK/$name.driver.log" 2>&1 || ok=0
        if [ "$ok" -eq 1 ]; then
          "$WORK/$name.sbin" > "$WORK/$name.s.got" 2>/dev/null
          got_rc=$?
          if [ "$got_rc" -ne "$want_rc" ] || ! cmp -s "$WORK/$name.s.got" "$want_file"; then
            ok=0
            why="-S build output differs"
          fi
        else
          why="-S link build failed"
        fi
      else
        why="-S compile failed"
      fi
    fi

    if [ "$ok" -eq 1 ]; then
      arc="$objdir/libproj.a"
      if ar rcs "$arc" "$objdir"/*.o 2>/dev/null; then
        if sh "$DRIVER" "$opt" -o "$WORK/$name.arc" "$arc" >> "$WORK/$name.driver.log" 2>&1; then
          "$WORK/$name.arc" > "$WORK/$name.arc.got" 2>/dev/null
          got_rc=$?
          if [ "$got_rc" -ne "$want_rc" ] || ! cmp -s "$WORK/$name.arc.got" "$want_file"; then
            ok=0
            why="archive link output differs"
          fi
        else
          ok=0
          why="archive link build failed"
        fi
      fi
    fi

    if [ "$ok" -eq 1 ]; then
      libobjs=
      for o in "$objdir"/*.o; do
        [ "$o" = "$mainobj" ] && continue
        libobjs="$libobjs $o"
      done
      ar rcs "$objdir/libproj2.a" $libobjs 2>/dev/null
      if sh "$DRIVER" "$opt" -L "$objdir" -lproj2 "$mainobj" -o "$WORK/$name.lib" >> "$WORK/$name.driver.log" 2>&1; then
        "$WORK/$name.lib" > "$WORK/$name.lib.got" 2>/dev/null
        got_rc=$?
        if [ "$got_rc" -ne "$want_rc" ] || ! cmp -s "$WORK/$name.lib.got" "$want_file"; then
          ok=0
          why="-l library link output differs"
        fi
      else
        ok=0
        why="-l library link build failed"
      fi
    fi

    if [ "$ok" -eq 1 ]; then
      sh "$DRIVER" -E -I "${dir}inc" "${dir}main.c" > "$WORK/$name.pp" 2> "$WORK/$name.pp.err"
      drc=$?
      if [ "$drc" -ne 0 ] || ! grep -q 'int main' "$WORK/$name.pp" || grep -q '^#include "' "$WORK/$name.pp"; then
        ok=0
        why="-E preprocess failed"
      fi
    fi

    if [ "$ok" -eq 1 ]; then
      passed=$((passed + 1))
      echo "ok $name (exit $want_rc)"
    else
      failed=$((failed + 1))
      echo "FAIL $name: $why"
    fi
  done
done

echo "ccdriver: $passed passed, $failed failed"
[ "$failed" -eq 0 ] || exit 1
exit 0
