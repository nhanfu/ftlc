#!/bin/sh
# rux/ccxx/check.sh: compiles each C++ program with the Rux path and with g++ and compares stdout and exit status.
#
#   RUL_LANG=<rul-lang> sh rux/ccxx/check.sh [FILE.cpp...]
#
# A file with a .in of the same name reads it as stdin. Without files: rux/ccxx/tests/*.cpp and rux/ccsema/cxx_corpus/*.cpp. "refused" counts inputs the front end exits 3 on.
here=$(cd "$(dirname "$0")" && pwd)
W=$(mktemp -d "${TMPDIR:-/tmp}/ccxx-check.XXXXXX") || exit 2
trap 'rm -rf "$W"' EXIT
[ $# -gt 0 ] || set -- "$here"/tests/*.cpp "$here"/../ccsema/cxx_corpus/*.cpp
pass=0 fail=0 refused=0
for f in "$@"; do
  [ -f "$f" ] || continue
  b=$(basename "$f" .cpp)
  g++ -w -std=c++20 "$f" -o "$W/ref" 2> "$W/err" || { echo "BAD $b: g++ does not compile it"; fail=$((fail+1)); continue; }
  in=${f%.cpp}.in
  [ -f "$in" ] || in=/dev/null
  timeout 10 "$W/ref" < "$in" > "$W/want" 2>/dev/null; want=$?
  rm -f "$W/got.bin"
  timeout 600 sh "$here/ftlc-rux-cxx.sh" -o "$W/got.bin" "$f" > "$W/log" 2>&1; rc=$?
  if [ "$rc" -eq 3 ]; then echo "refused $b"; refused=$((refused+1)); continue; fi
  if [ "$rc" -ne 0 ]; then echo "FAIL $b: compile status $rc: $(tail -1 "$W/log")"; fail=$((fail+1)); continue; fi
  timeout 10 "$W/got.bin" < "$in" > "$W/got" 2>/dev/null; got=$?
  if [ "$got" -eq "$want" ] && cmp -s "$W/got" "$W/want"; then pass=$((pass+1));
  else echo "FAIL $b: status $got (want $want)"; diff "$W/want" "$W/got" | head -5; fail=$((fail+1)); fi
done
echo "ccxx: $pass passed, $refused refused, $fail failed"
[ "$fail" -eq 0 ]
