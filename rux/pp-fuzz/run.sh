#!/bin/sh
# run.sh [FTLC] [PP]: rerun every check in this directory.
#
#  1. Build the port (../pp/pp.rux, read only) into $TMPDIR/ppfuzz/pp with $RUL_LANG/rux/build/ruxc, unless PP is given.
#  2. Cases: for each cases/NAME.c|.cpp, check that FTLC still gives NAME.expect / NAME.status (REF-CHANGED if not), and
#     compare the port with it: DIFFERS (the difference is still there), SAME (the port now agrees: FIXED).
#  3. Hand-written inputs (hand/, from hand_gen.py): check.sh counts.
#  4. Random inputs: gen.py with seed 1, 300 files, check.sh counts.
#
# FTLC defaults to $FTLC_REF or the read-only reference build. Exit status 1 if a reference no longer matches, or a case
# is now SAME (the difference is fixed and the case should be updated), 0 otherwise.
D=$(cd "$(dirname "$0")" && pwd)
FTLC=${1:-${FTLC_REF:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2}}
FTLC=$(realpath "$FTLC") || exit 2
T=${TMPDIR:?set TMPDIR to the scratch directory}/ppfuzz
mkdir -p "$T" || exit 2
export FTLC_NOCACHE=1
if [ -n "$2" ]; then
  P=$(realpath "$2") || exit 2
else
  RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/develop-merge}
  P=$T/pp
  (cd "$D/../pp" && timeout 600 "$RUL_LANG/rux/build/ruxc" --lib=pp pp.rux "$P") || { echo "build of the port failed" >&2; exit 2; }
fi
# the predefined macros of each language, as check.sh makes them (a C++ predefined list defines __cplusplus, and the
# port reads the language from it)
: > "$T/e.c"
: > "$T/e.cpp"
"$FTLC" -E -dM "$T/e.c" > "$T/predef.c" || exit 2
"$FTLC" -E -dM "$T/e.cpp" > "$T/predef.cpp" || exit 2
same=0; differs=0; refchanged=0; fixed=0
cd "$D/cases" || exit 2
echo "cases:"
for f in *.c *.cpp; do
  [ -f "$f" ] || continue
  n=${f%.*}
  case $f in *.c) pre=$T/predef.c ;; *) pre=$T/predef.cpp ;; esac
  if timeout 20 "$FTLC" -E -Iinc "$f" > "$T/want" 2> /dev/null; then st=ok; else st=error; : > "$T/want"; fi
  if [ "$st" != "$(cat "$n.status")" ] || ! cmp -s "$T/want" "$n.expect"; then
    echo "  REF-CHANGED $n"; refchanged=$((refchanged + 1)); continue
  fi
  if [ "$st" = ok ]; then
    timeout 20 "$P" --predef "$pre" --cwd "$PWD" -I inc "$f" > "$T/got" 2> /dev/null
    rc=$?
    if [ $rc = 0 ] && cmp -s "$T/got" "$n.expect"; then ans=SAME; else ans=DIFFERS; fi
  else
    timeout 20 "$P" --predef "$pre" --cwd "$PWD" -I inc "$f" > /dev/null 2>&1
    if [ $? = 0 ]; then ans=DIFFERS; else ans=SAME; fi
  fi
  echo "  $ans $n (FTLC $st)"
  case $ans in SAME) fixed=$((fixed + 1)) ;; *) differs=$((differs + 1)) ;; esac
done
echo "  differs: $differs, same as FTLC: $fixed, reference changed: $refchanged"
cd "$D" || exit 2
echo "hand-written inputs:"
sh -c 'timeout 900 ./check.sh "$0" "$1" hand/*.c hand/*.cpp' "$FTLC" "$P" | tail -1
echo "random inputs (gen.py seed 1, 300 files):"
rm -rf "$T/gen" && python3 "$D/gen.py" "$T/gen" 300 1 && cp -r "$D/hand/inc" "$T/gen/" && \
  (cd "$T/gen" && timeout 1800 "$D/check.sh" "$FTLC" "$P" g*.c g*.cpp) | tail -1
[ "$refchanged" = 0 ] && [ "$fixed" = 0 ]
