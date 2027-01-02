#!/bin/sh
# check.sh FTLC PP [FILE...]: compare `PP FILE` with `FTLC -E FILE` byte for byte. FTLC is the C++ compiler, PP the built
# pp.rux. Without files, every .c and .cpp of tests/ is compared. INC is the include directory (default inc). As FTLC does,
# a .c or .h file is read as C and everything else as C++.
#
# A file may name its options in its first line as `OPTS: ...` in a comment (for example `// OPTS: -std=c17 -UFOO`).
# They go to both programs; the predefined macros are made with the -std= and -ansi of them only. The directory of the
# run is passed to PP as --cwd, for -include.
D=$(cd "$(dirname "$0")" && pwd)
F=$(realpath "$1") && P=$(realpath "$2") || exit 2
shift 2
W=$(mktemp -d) || exit 2
trap 'rm -rf "$W"' EXIT
export FTLC_NOCACHE=1
: > "$W/e.c"
: > "$W/e.cpp"
printf '#include <immintrin.h>\n' > "$W/i.c"
printf '#include <immintrin.h>\n' > "$W/i.cpp"
# the predefined macros of each language, the intrinsic macros FTLC adds to them for a unit with an x86 header
"$F" -E -dM "$W/e.c" > "$W/predef.c" || exit 2
"$F" -E -dM "$W/e.cpp" > "$W/predef.cpp" || exit 2
"$F" -E -dM "$W/i.c" | grep -vxF -f "$W/predef.c" > "$W/intr.c" || exit 2
"$F" -E -dM "$W/i.cpp" | grep -vxF -f "$W/predef.cpp" > "$W/intr.cpp" || exit 2
if [ $# = 0 ]; then cd "$D/tests" || exit 2; set -- *.c *.cpp; fi
same=0
differ=0
for f in "$@"; do
  [ -f "$f" ] || continue
  case $f in *.c | *.h) lang=c ;; *) lang=cpp ;; esac
  opts=$(sed -n '1s|.*OPTS: *||p' "$f")
  stdopts=""
  for o in $opts; do case $o in -std=* | -ansi) stdopts="$stdopts $o" ;; esac; done
  # the predefined text for this language and standard
  pre=$W/predef.$lang
  if [ -n "$stdopts" ]; then
    "$F" -E -dM $stdopts "$W/e.$lang" > "$W/pre.$lang" || exit 2
    pre=$W/pre.$lang
  fi
  intr=$W/intr.$lang
  # shellcheck disable=SC2086
  if ! timeout 20 "$F" -E $opts -I"${INC:-inc}" "$f" > "$W/want" 2> /dev/null; then echo "SKIP $f (ftlc fails)"; continue; fi
  # shellcheck disable=SC2086
  timeout 20 "$P" --predef "$pre" --intrinsics "$intr" --cwd "$PWD" $opts -I "${INC:-inc}" "$f" > "$W/got" 2> "$W/err"
  rc=$?
  if [ $rc = 0 ] && cmp -s "$W/want" "$W/got"; then
    same=$((same + 1))
  else
    differ=$((differ + 1))
    echo "DIFF $f (exit $rc) $(head -c 200 "$W/err")"
    [ -z "$VERBOSE" ] || diff "$W/want" "$W/got" | head -20
  fi
done
echo "same: $same, different: $differ"

# refuse/*.c, with the predefined GNU attribute macro in effect:
#   kept_*.c  packed and aligned change a layout: status 0 and the marker named by the `WANT:` line is in the output
#   ok_*.c    the other attributes are dropped by the macro, with status 0
#   the rest  an attribute the port cannot keep (vector_size): status 3 and no output
rbad=0
for f in "$D"/refuse/*.c; do
  [ -f "$f" ] || continue
  case $(basename "$f") in
    ok_* | kept_*) want=0 ;;
    *) want=3 ;;
  esac
  mark=$(sed -n 's|.*WANT: *||p' "$f")
  "$P" --predef "$D/../ccast/inc/predef-c.txt" "$f" > "$W/rout" 2> "$W/rerr"
  rc=$?
  if [ "$rc" -ne "$want" ] || { [ "$want" -eq 3 ] && [ -s "$W/rout" ]; }; then
    rbad=$((rbad + 1))
    echo "FAIL attribute $(basename "$f"): status $rc, want $want"
  elif [ -n "$mark" ] && ! grep -q -- "$mark" "$W/rout"; then
    rbad=$((rbad + 1))
    echo "FAIL attribute $(basename "$f"): no $mark in the output"
  fi
done
echo "attributes: $rbad failed"
[ "$differ" = 0 ] && [ "$rbad" = 0 ]
