#!/bin/sh
# ftlc-rux-cxx.sh: compiles one C++ file to a program with the Rux pipeline.
#
#   RUL_LANG=<rul-lang> sh rux/ccxx/ftlc-rux-cxx.sh [-I DIR] [-D NAME[=V]] -o OUT FILE.cpp
#
# Exit status 3: the C++ front end does not cover the input.
set -u
case $0 in */*) SCRIPT_DIR=${0%/*} ;; *) SCRIPT_DIR=. ;; esac
ROOT=$(cd "$SCRIPT_DIR/../.." && pwd) || exit 2
RUL_LANG=${RUL_LANG:?set RUL_LANG to a built rul-lang checkout}
RUXC="$RUL_LANG/rux/build/ruxc"
TMPDIR=${TMPDIR:-/tmp}
BUILD=${FTLC_RUX_BUILD:-$TMPDIR/ftlc-rux-build}
mkdir -p "$BUILD" || exit 2

OUT=a.out
SRC=
OPTS=
while [ $# -gt 0 ]; do
  case $1 in
    -o) OUT=$2; shift 2 ;;
    -I|-D) OPTS="$OPTS $1$2"; shift 2 ;;
    -I*|-D*) OPTS="$OPTS $1"; shift ;;
    -*) shift ;;
    *) SRC=$1; shift ;;
  esac
done
[ -n "$SRC" ] || { echo "usage: ftlc-rux-cxx.sh -o OUT FILE.cpp" >&2; exit 2; }

build() { # NAME SOURCE DIR...
  name=$1 src=$2
  shift 2
  if [ ! -x "$BUILD/$name" ] || [ -n "$(find "$@" -name '*.rux' -newer "$BUILD/$name" -print 2>/dev/null | head -1)" ]; then
    "$RUXC" --lib="$ROOT/rux" "$src" "$BUILD/$name.tmp.$$" >"$BUILD/$name.log" 2>&1 || {
      cat "$BUILD/$name.log" >&2; echo "ftlc-rux-cxx.sh: failed to build $name" >&2; exit 2; }
    mv "$BUILD/$name.tmp.$$" "$BUILD/$name" || exit 2
  fi
}
build pp "$ROOT/rux/pp/pp.rux" "$ROOT/rux/pp"
build ccxx "$ROOT/rux/ccxx/ccxx.rux" "$ROOT/rux/ccxx" "$ROOT/rux/ccsema" "$ROOT/rux/ccast" "$ROOT/rux/irlib"
build ccemit "$ROOT/rux/ccemit/ccemit.rux" "$ROOT/rux/ccemit" "$ROOT/rux/irlib"

WORK=$(mktemp -d "$TMPDIR/ftlc-rux-cxx.XXXXXX") || exit 2
trap 'rm -rf "$WORK"' EXIT HUP INT TERM
case $SRC in */*) srcdir=${SRC%/*} ;; *) srcdir=. ;; esac
"$BUILD/pp" --predef "$ROOT/rux/ccast/inc/predef-cpp.txt" -I "$srcdir" $OPTS -I "$ROOT/rux/ccast/inc" \
  -I /usr/include/x86_64-linux-gnu -I /usr/include "$SRC" > "$WORK/unit.ii" || exit $?
"$BUILD/ccxx" < "$WORK/unit.ii" > "$WORK/unit.raw" || exit $?
# the C driver's irfin step is not run: it expects main renamed to __rux_user_main
# qualified names are not assembler symbols
awk -f "$ROOT/rux/ccxx/mangle.awk" "$WORK/unit.raw" > "$WORK/unit.ir"
"$BUILD/ccemit" < "$WORK/unit.ir" > "$WORK/unit.s" || { echo "ftlc-rux-cxx.sh: ccemit refused the IR" >&2; exit 1; }
RUL_LANG="$RUL_LANG" FTLC_RUX_BUILD="$BUILD" sh "$ROOT/rux/ccdriver/ftlc-rux.sh" \
  "$WORK/unit.s" "$ROOT/rux/ccxx/rt/rt.c" -o "$OUT"
