#!/bin/sh
# ftlc-rux.sh FILE.c -o OUT: compile one C file through the Rux pipeline
# (rux/pp | rux/ccsema/lower/lower.rux | rux/ccemit), then as and ld.

set -u

usage() {
  echo "usage: ftlc-rux.sh FILE.c -o OUT" >&2
  exit 2
}

ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 2
RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
RUXC="$RUL_LANG/rux/build/ruxc"
TMPDIR=${TMPDIR:-/tmp}
BUILD=${FTLC_RUX_BUILD:-$TMPDIR/ftlc-rux-build}

FILE=
OUT=
while [ $# -gt 0 ]; do
  case $1 in
    -o)
      [ $# -ge 2 ] || usage
      OUT=$2
      shift 2
      ;;
    -o*)
      OUT=${1#-o}
      shift
      ;;
    -*)
      usage
      ;;
    *)
      [ -z "$FILE" ] || usage
      FILE=$1
      shift
      ;;
  esac
done
[ -n "$FILE" ] && [ -n "$OUT" ] || usage

mkdir -p "$BUILD" "$TMPDIR" || exit 2

is_stale() {
  bin=$1
  shift
  [ -x "$bin" ] || return 0
  [ -n "$(find "$@" -name '*.rux' -newer "$bin" -print -quit 2>/dev/null)" ]
}

build_prog() {
  name=$1
  src=$2
  shift 2
  bin="$BUILD/$name"
  if is_stale "$bin" "$@"; then
    tmp="$bin.tmp.$$"
    if ! "$RUXC" --lib="$ROOT/rux" "$src" "$tmp"; then
      rm -f "$tmp"
      exit 2
    fi
    mv "$tmp" "$bin" || exit 2
  fi
}

build_prog pp "$ROOT/rux/pp/pp.rux" "$ROOT/rux/pp"
build_prog lower "$ROOT/rux/ccsema/lower/lower.rux" "$ROOT/rux/ccsema" "$ROOT/rux/ccast" "$ROOT/rux/irlib"
build_prog ccemit "$ROOT/rux/ccemit/ccemit.rux" "$ROOT/rux/ccemit" "$ROOT/rux/irlib"

START_OBJ="$BUILD/start.o"
if [ ! -f "$START_OBJ" ] || [ "$ROOT/rux/ccemit/start.s" -nt "$START_OBJ" ]; then
  tmp="$START_OBJ.tmp.$$"
  if ! as -o "$tmp" "$ROOT/rux/ccemit/start.s"; then
    rm -f "$tmp"
    exit 2
  fi
  mv "$tmp" "$START_OBJ" || exit 2
fi

WORK=$(mktemp -d "$TMPDIR/ftlc-rux.XXXXXX") || exit 2
trap 'rm -rf "$WORK"' EXIT HUP INT TERM

fail() {
  rc=$1
  rm -f "$OUT"
  exit "$rc"
}

srcdir=$(dirname "$FILE")
"$BUILD/pp" -I "$srcdir" "$FILE" > "$WORK/unit.i" || fail $?
sed '/^#/d' "$WORK/unit.i" > "$WORK/unit.c" || fail $?
"$BUILD/lower" < "$WORK/unit.c" > "$WORK/unit.ir" || fail $?
"$BUILD/ccemit" < "$WORK/unit.ir" > "$WORK/unit.s" || fail $?
as -o "$WORK/unit.o" "$WORK/unit.s" || fail $?
ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$OUT" "$START_OBJ" "$WORK/unit.o" -lc || fail $?
exit 0
