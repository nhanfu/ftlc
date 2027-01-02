#!/bin/sh
# ftlc-rux-cxx.sh: compiles one C++ file to a program with the Rux pipeline.
#
#   RUL_LANG=<rul-lang> sh rux/ccxx/ftlc-rux-cxx.sh [-I DIR] [-D NAME[=V]] [--intrinsics FILE] -o OUT FILE.cpp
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
INCS=
while [ $# -gt 0 ]; do
  case $1 in
    -o) OUT=$2; shift 2 ;;
    --intrinsics) OPTS="$OPTS --intrinsics $2"; shift 2 ;;
    -I) OPTS="$OPTS $1$2"; INCS="$INCS $2"; shift 2 ;;
    -D) OPTS="$OPTS $1$2"; shift 2 ;;
    -I*) OPTS="$OPTS $1"; INCS="$INCS ${1#-I}"; shift ;;
    -D*) OPTS="$OPTS $1"; shift ;;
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
# FTLC keeps its library image and the sources of its runtime in files that mkimage and mkembed write. As source they
# are more than the front end takes: it reads stubs of the two files, and the driver links the bytes themselves.
mkdir "$WORK/stub" "$WORK/data" || exit 2
for d in $INCS; do
  if [ -f "$d/libimage_embed.cpp" ] && [ -f "$d/libimage.bin" ]; then
    # what comes before the bytes: the declarations and the size
    sed '/^#if defined(__has_embed)/,$d' "$d/libimage_embed.cpp" > "$WORK/stub/libimage_embed.cpp" || exit 2
    cp "$d/libimage.bin" "$WORK/data/lib_image.bin" || exit 2
  fi
  if [ -f "$d/runtime_embed.cpp" ] && grep -q '= R"FTLRT($' "$d/runtime_embed.cpp"; then
    # each `const char* const NAME = R"FTLRT(...)FTLRT";` becomes a pointer to the linked data __ftlc_NAME
    awk -v dir="$WORK/data" '
      inside {
        i = index($0, ")FTLRT\";")
        if (i) { printf "%s", substr($0, 1, i - 1) > out; close(out); inside = 0 }
        else print > out
        next
      }
      /^const char\* const [a-z_]+ = R"FTLRT\($/ {
        print "extern const char __ftlc_" $4 "[];"
        print "const char* const " $4 " = __ftlc_" $4 ";"
        out = dir "/__ftlc_" $4 ".bin"; printf "\n" > out; inside = 1
        next
      }
      { print }' "$d/runtime_embed.cpp" > "$WORK/stub/runtime_embed.cpp" || exit 2
  fi
done
"$BUILD/pp" --predef "$ROOT/rux/ccast/inc/predef-cpp.txt" -I "$WORK/stub" -I "$srcdir" $OPTS -I "$ROOT/rux/ccxx/inc" -I "$ROOT/rux/ccast/inc" \
  -I /usr/include/x86_64-linux-gnu -I /usr/include "$SRC" > "$WORK/unit.ii" || exit $?
# a call that needs a new instance of a function template ends the front end with status 10 and the request on its
# output; it runs again with every request in front of the unit
: > "$WORK/inst"
int128=
if grep -qwE '__int128|__uint128_t' "$WORK/unit.ii"; then int128=$ROOT/rux/ccxx/rt/int128.hpp; fi
round=0
while :; do
  cat "$ROOT/rux/ccxx/rt/predef.hpp" ${int128:+"$int128"} "$WORK/inst" "$WORK/unit.ii" | "$BUILD/ccxx" > "$WORK/unit.raw"
  rc=$?
  [ "$rc" -eq 10 ] || break
  round=$((round + 1))
  [ "$round" -le 200 ] || exit 3
  # the same request twice means the instance did not help
  grep -qxF -- "$(tail -n 1 "$WORK/unit.raw")" "$WORK/inst" && exit 3
  cat "$WORK/unit.raw" >> "$WORK/inst"
done
[ "$rc" -eq 0 ] || exit "$rc"
# the C driver's irfin step is not run: it expects main renamed to __rux_user_main
# qualified names are not assembler symbols
awk -f "$ROOT/rux/ccxx/mangle.awk" "$WORK/unit.raw" > "$WORK/unit.ir"
# The front end makes a definition of every `extern` declaration. Where the data is linked, or is the C library's
# environ, that definition goes; of a variable the stubs declare and then define, only the last one stays.
data=
for f in "$WORK"/data/*.bin; do
  [ -f "$f" ] || continue
  f=${f##*/}
  data="$data ${f%.bin}"
done
awk -v linked="environ$data" -v twice="${data:+runtime_source prelude_source runtime_source_size prelude_source_size lib_source_hash lib_image_size}" '
  BEGIN { split(linked, a, " "); for (i in a) gone[a[i]] = 1; split(twice, b, " "); for (i in b) last[b[i]] = 0 }
  { line[NR] = $0 }
  $1 == ";" && $2 == "global" { n = substr($4, 6); name[NR] = n; if (n in last) last[n] = NR }
  END {
    for (i = 1; i <= NR; i++) {
      if (i in name) {
        n = name[i]
        if ((n in gone) || ((n in last) && last[n] != i)) sub(/ undef=0 /, " undef=1 ", line[i])
      }
      print line[i]
    }
  }' "$WORK/unit.ir" > "$WORK/unit.def" && mv "$WORK/unit.def" "$WORK/unit.ir" || exit 1
# ccemit holds one function at a time: first each function's header and the module's lines, then the functions
awk 'pass == 2 && FNR == 1 { print "; bodies 1" }
  pass == 1 && /^;/ { print }
  pass == 1 && /^func / { print; print "}"; print "" }
  pass == 2 && !/^;/ { print }' pass=1 "$WORK/unit.ir" pass=2 "$WORK/unit.ir" > "$WORK/unit.parts"
"$BUILD/ccemit" --stream < "$WORK/unit.parts" > "$WORK/unit.s" || { echo "ftlc-rux-cxx.sh: ccemit refused the IR" >&2; exit 1; }
RUL_LANG="$RUL_LANG" FTLC_RUX_BUILD="$BUILD" sh "$ROOT/rux/ccdriver/ftlc-rux.sh" \
  "$WORK/unit.s" "$ROOT/rux/ccxx/rt/rt.c" "$ROOT/rux/ccxx/rt/sync.c" "$ROOT/rux/ccxx/rt/regex.c" "$ROOT/rux/ccxx/rt/posix.c" \
  $(for f in "$WORK"/data/*.bin; do [ -f "$f" ] && printf '%s ' "$f"; done) -o "$OUT"
