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
build_prog ccemit "$ROOT/rux/ccemit/ccemit.rux" "$ROOT/rux/ccemit" "$ROOT/rux/irlib" "$ROOT/rux/ccast/fnum.rux"
build_prog meta "$ROOT/rux/ccdriver/meta.rux" "$ROOT/rux/ccdriver/parts" "$ROOT/rux/ccast"
build_prog pf "$ROOT/rux/ccdriver/pf.rux" "$ROOT/rux/ccdriver/pf.rux"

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
sed '/^#/d' "$WORK/unit.i" > "$WORK/unit.raw.c" || fail $?
sed -E 's/(^|[^A-Za-z0-9_])void[[:space:]]+exit([^A-Za-z0-9_])/\1int exit\2/g' \
  "$WORK/unit.raw.c" > "$WORK/unit.c" || fail $?
sed -E '/^[[:space:]]*(extern[[:space:]]+)?(int|void|unsigned|long|char)[[:space:]]+printf[[:space:]]*\(.*\.\.\..*\)[[:space:]]*;/d' \
  "$WORK/unit.c" > "$WORK/unit.nopf.c" || fail 2

PRELUDE="$WORK/prelude.c"
STUBS="$WORK/stubs"
: > "$PRELUDE"
: > "$STUBS"
for spec in \
  "putchar|int putchar(int c) { return 0; }" \
  "abs|int abs(int x) { return 0; }" \
  "exit|int exit(int code) { return 0; }"
do
  name=${spec%%|*}
  def=${spec#*|}
  if ! grep -Eq "^[A-Za-z_][A-Za-z0-9_*[:space:]]*[[:space:]]${name}[[:space:]]*[(][^;{}]*[)][[:space:]]*[{]" "$WORK/unit.c"; then
    printf '%s\n' "$def" >> "$PRELUDE" || fail 2
    printf '%s\n' "$name" >> "$STUBS" || fail 2
  fi
done
"$BUILD/pf" < "$WORK/unit.nopf.c" > "$WORK/unit.pf.c" || fail $?
cat "$PRELUDE" "$WORK/unit.pf.c" > "$WORK/unit.stitched.c" || fail 2
"$BUILD/lower" < "$WORK/unit.stitched.c" > "$WORK/unit.raw.ir" || fail $?
awk -v stubs="$STUBS" '
  BEGIN {
    while ((getline line < stubs) > 0) {
      if (line != "") names[line] = 1
    }
    close(stubs)
    skip = 0
  }
  /^func / {
    hdr = $0
    sub(/^func /, "", hdr)
    sub(/\(.*/, "", hdr)
    if ((hdr in names) || hdr ~ /^__rux_pf_[0-9]+$/) skip = 1
  }
  skip == 1 {
    if (/^}$/) skip = 0
    next
  }
  $0 != "" {
    print
    if ($0 == "}") print ""
  }
' "$WORK/unit.raw.ir" > "$WORK/unit.ir0" || fail 2
sed -E 's/@__rux_pf_[0-9]+/@printf/g' "$WORK/unit.ir0" > "$WORK/unit.ir" || fail 2
"$BUILD/meta" < "$WORK/unit.stitched.c" > "$WORK/unit.meta" || fail $?
cat "$WORK/unit.meta" "$WORK/unit.ir" > "$WORK/unit.full.ir" || fail 2
"$BUILD/ccemit" < "$WORK/unit.full.ir" > "$WORK/unit.s" || fail $?
as -o "$WORK/unit.o" "$WORK/unit.s" || fail $?
ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$OUT" "$START_OBJ" "$WORK/unit.o" -lc || fail $?
exit 0
