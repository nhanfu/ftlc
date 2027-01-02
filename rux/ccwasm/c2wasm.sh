#!/bin/sh
# c2wasm.sh: compile one C source file with the Rux front end and ccwasm.
#
#   c2wasm.sh [--wasm32|--wasm64] [-o FILE] SOURCE.c
#
# The source is compiled together with wasmrt.c (output, memory, strings and
# common libc helpers).  The result is an FTLC IR text file if -o ends in .ir,
# otherwise a WebAssembly module.
set -u
ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
RUXC="$RUL_LANG/rux/build/ruxc"
TMPDIR=${TMPDIR:-/tmp}
BUILD=${FTLC_CCWASM_BUILD:-$TMPDIR/ccwasm-build}
mkdir -p "$BUILD" "$TMPDIR" || exit 2

is_stale() {
  local bin=$1
  shift
  [ -x "$bin" ] || return 0
  local f
  for f in "$@"; do
    [ -f "$f" ] && [ "$f" -nt "$bin" ] && return 0
  done
  return 1
}

build_prog() {
  local name=$1 src=$2
  shift 2
  local bin="$BUILD/$name"
  if is_stale "$bin" "$src" "$@"; then
    local tmp="$bin.tmp.$$"
    if ! "$RUXC" --lib="$ROOT/rux" "$src" "$tmp"; then
      rm -f "$tmp"
      echo "c2wasm.sh: failed to build $name" >&2
      exit 2
    fi
    mv "$tmp" "$bin" || exit 2
  fi
}

build_prog ccwasm "$ROOT/rux/ccwasm/ccwasm.rux" "$ROOT/rux/ccwasm/ccwasm.rux" \
  "$ROOT"/rux/ccwasm/parts/*.rux "$ROOT/rux/irlib/ir.rux"
build_prog pp "$ROOT/rux/pp/pp.rux" "$ROOT"/rux/pp/*.rux "$ROOT"/rux/pp/parts/*.rux
build_prog minify "$ROOT/rux/ccdriver/minify.rux" "$ROOT/rux/ccdriver/minify.rux"
build_prog pf "$ROOT/rux/ccdriver/pf.rux" "$ROOT/rux/ccdriver/pf.rux"
build_prog meta "$ROOT/rux/ccdriver/meta.rux" "$ROOT/rux/ccdriver/meta.rux" "$ROOT"/rux/ccdriver/parts/*.rux "$ROOT"/rux/ccast/*.rux
build_prog lower "$ROOT/rux/ccsema/lower/lower.rux" "$ROOT"/rux/ccsema/lower/*.rux \
  "$ROOT"/rux/ccsema/*.rux "$ROOT"/rux/ccast/*.rux

WASM_FLAGS=
OUT=
SRC=
INC=
DEF=
while [ $# -gt 0 ]; do
  case $1 in
    --wasm32|--wasm64) WASM_FLAGS="$WASM_FLAGS $1"; shift ;;
    -o) [ $# -ge 2 ] || exit 2; OUT=$2; shift 2 ;;
    -o*) OUT=${1#-o}; shift ;;
    -I) [ $# -ge 2 ] || exit 2; INC="$INC -I $2"; shift 2 ;;
    -I*) INC="$INC $1"; shift ;;
    -D) [ $# -ge 2 ] || exit 2; DEF="$DEF -D$2"; shift 2 ;;
    -D*) DEF="$DEF $1"; shift ;;
    -*) exit 2 ;;
    *) SRC=$1; shift ;;
  esac
done
[ -n "$SRC" ] || { echo "usage: c2wasm.sh [--wasm32|--wasm64] [-o FILE] SOURCE.c" >&2; exit 2; }

WORK=$(mktemp -d "$TMPDIR/c2wasm.XXXXXX") || exit 2
trap 'rm -rf "$WORK"' EXIT HUP INT TERM

INCDIR=$(dirname "$SRC")
{
  cat "$ROOT/rux/ccwasm/wasmrt.c" || exit 2
  printf '\n#line 1 "%s"\n' "$SRC" || exit 2
  cat "$SRC" || exit 2
} > "$WORK/src.c" || exit 2
# shellcheck disable=SC2086
"$BUILD/pp" --predef "$ROOT/rux/ccast/inc/predef-c.txt" \
  -I "$INCDIR" -D_DEFAULT_SOURCE=1 -Dmain=__rux_user_main $INC $DEF \
  -I "$ROOT/rux/ccast/inc" -I "$ROOT/rux/ccdriver/inc" \
  -I /usr/include/x86_64-linux-gnu -I /usr/include \
  "$WORK/src.c" > "$WORK/unit.i" || exit $?
# front FILE.i OUT.c CTORS: what ftlc-rux.sh does between the preprocessor and meta: the __int128 and _Complex preludes,
# then minify, which also writes the constructors and destructors of the unit on standard error
front() {
  if grep -qwE '__int128|__int128_t|__uint128_t' "$1"; then
    { cat "$ROOT/rux/ccdriver/rt/int128.h" && awk -f "$ROOT/rux/ccdriver/int128.awk" "$1"; } > "$1.w" || return 2
    mv "$1.w" "$1" || return 2
  fi
  if grep -qwE '_Complex|__complex__' "$1"; then
    { cat "$ROOT/rux/ccdriver/rt/complex_types.h" "$ROOT/rux/ccdriver/rt/complex.h" &&
      awk -f "$ROOT/rux/ccdriver/complex.awk" "$1"; } > "$1.w" || return 2
    mv "$1.w" "$1" || return 2
  fi
  "$BUILD/minify" < "$1" > "$2" 2> "$3" || { cat "$3" >&2; return 2; }
  # ccwasm's start code calls each __rux_ctor_<i> before main
  n=0
  if grep -q '^[cd] ' "$3"; then echo "int atexit(void (*)(void));" >> "$2"; fi
  while read -r kind name; do
    n=$((n + 1))
    case $kind in
      c) echo "void __rux_ctor_$n(void) { $name(); }" >> "$2" ;;
      d) echo "void __rux_ctor_$n(void) { atexit($name); }" >> "$2" ;;
    esac
  done < "$3"
  return 0
}
front "$WORK/unit.i" "$WORK/unit.c" "$WORK/ctors" || exit $?

"$BUILD/pf" < "$WORK/unit.c" > "$WORK/unit.pf.c" || exit $?

awk '
function repl(line,   out, i, c, st, n) {
  out = ""
  i = 1
  st = 0
  n = length(line)
  while (i <= n) {
    c = substr(line, i, 1)
    if (st == 0) {
      if (c == "\"") { st = 1; out = out c; i = i + 1 }
      else if (c == "\047") { st = 2; out = out c; i = i + 1 }
      else if (substr(line, i, 6) == "printf" &&
               (i == 1 || substr(line, i - 1, 1) !~ /[A-Za-z0-9_]/) &&
               (i + 6 > n || substr(line, i + 6, 1) !~ /[A-Za-z0-9_]/)) {
        out = out "__rux_printf"
        i = i + 6
      } else { out = out c; i = i + 1 }
    } else if (st == 1) {
      out = out c
      if (c == "\\") {
        if (i < n) { out = out substr(line, i + 1, 1); i = i + 2 }
        else i = i + 1
      } else {
        if (c == "\"") st = 0
        i = i + 1
      }
    } else {
      out = out c
      if (c == "\\") {
        if (i < n) { out = out substr(line, i + 1, 1); i = i + 2 }
        else i = i + 1
      } else {
        if (c == "\047") st = 0
        i = i + 1
      }
    }
  }
  return out
}
{ line = $0; print repl(line) }
' < "$WORK/unit.pf.c" > "$WORK/unit.wrap.c" || exit 2
awk '
/^int __rux_pf_[0-9]+\(/ {
  line = $0
  sub(/;$/, "", line)
  inner = line
  sub(/^[^(]*\(/, "", inner)
  sub(/\)$/, "", inner)
  n = split(inner, arr, ", ")
  call = ""
  for (i = 1; i <= n; i++) {
    a = arr[i]
    sub(/^.* /, "", a)
    sub(/^\*+/, "", a)
    if (i > 1) call = call ", "
    call = call a
  }
  print line " {"
  print "  return __rux_printf(" call ");"
  print "}"
  next
}
' < "$WORK/unit.pf.c" > "$WORK/wrappers.c" || exit 2
cat "$WORK/unit.wrap.c" "$WORK/wrappers.c" > "$WORK/all.c" || exit 2

"$BUILD/meta" < "$WORK/all.c" > "$WORK/unit.meta" || exit $?
# The synthetic main only has to reach functions defined by the user; the
# runtime functions are reached through the calls the user program makes.
# Get the user function list from the user translation unit (without the
# runtime definitions, whose names already have system prototypes).
# shellcheck disable=SC2086
"$BUILD/pp" --predef "$ROOT/rux/ccast/inc/predef-c.txt" \
  -I "$INCDIR" -D_DEFAULT_SOURCE=1 -Dmain=__rux_user_main $INC $DEF \
  -I "$ROOT/rux/ccast/inc" -I "$ROOT/rux/ccdriver/inc" \
  -I /usr/include/x86_64-linux-gnu -I /usr/include \
  "$SRC" > "$WORK/user.i" || exit $?
front "$WORK/user.i" "$WORK/user.c" "$WORK/user.ctors" || exit $?
"$BUILD/pf" < "$WORK/user.c" > "$WORK/user.pf.c" || exit $?
"$BUILD/meta" < "$WORK/user.pf.c" > "$WORK/user.meta" || exit $?
tr ' ' '\n' < "$WORK/user.meta" | sed -n 's/^fndef=//p' > "$WORK/fndefs" || exit 2
{
  while IFS=: read -r np st name; do
    [ -n "$name" ] || continue
    printf 'int %s();\n' "$name"
  done < "$WORK/fndefs"
  printf 'int __ftl_exit();\nint __ftl_wasi_init();\nint main(void) {'
  while IFS=: read -r np st name; do
    [ -n "$name" ] || continue
    printf ' %s();' "$name"
  done < "$WORK/fndefs"
  printf ' __ftl_wasi_init(); __ftl_exit(0); return 0; }\n\n'
} > "$WORK/synth.c" || exit 2
cat "$WORK/synth.c" "$WORK/all.c" > "$WORK/lower.c" || exit 2
"$BUILD/lower" < "$WORK/lower.c" > "$WORK/raw.ir" || exit $?
awk '
  /^func main\(/ { skip = 1; next }
  skip == 1 { if ($0 == "}") { skip = 0 } next }
  !started && $0 == "" { next }
  { gsub(/__rux_user_main/, "main"); print; started = 1 }
' "$WORK/raw.ir" > "$WORK/unit.ir" || exit 2

case "$OUT" in
  *.ir)
    cat "$WORK/unit.meta" "$WORK/unit.ir" > "$OUT" || exit 2
    ;;
  *)
    OUTARG=
    if [ -n "$OUT" ]; then OUTARG="-o $OUT"; fi
    # shellcheck disable=SC2086
    cat "$WORK/unit.meta" "$WORK/unit.ir" | "$BUILD/ccwasm" $WASM_FLAGS $OUTARG || exit $?
    ;;
esac
