#!/bin/sh
# rux/ccsema/typing_check.sh: checks ccsema.typing (typing_tool.rux) against FTLC's typed dump. For each C input of
# corpus/task2_integers, corpus/task3_operators and ref/tests: the parser (rux/ccast/tu.rux) gives the tree, the typing
# tool gives its types and categories, and the output must equal the functions section of the dump (SYMREF), normalised
# the way the tree of the typing tool is: each function is `func NAME`, the parameter and local lines are dropped, and a
# declaration without a body is dropped. A file the parser (status 3) or the typing (status 3) does not cover counts as
# unsupported.
#
# usage: typing_check.sh        (SYMREF: the dump binary; RUXC: ruxc; TMPDIR: a private scratch directory)
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/.." && pwd)
symref=${SYMREF:-/home/nhanjs/projects/ftlc-oc/_run/sym-ref}
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
scratch=${TMPDIR:-/tmp}/typing-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT

timeout 900 "$ruxc" --lib="$rux" "$rux/ccast/tu.rux" "$scratch/tu" > "$scratch/build.log" 2>&1 || { echo "FAIL build tu"; cat "$scratch/build.log"; exit 2; }
timeout 900 "$ruxc" --lib="$rux" "$here/typing_tool.rux" "$scratch/typing" > "$scratch/build.log" 2>&1 || { echo "FAIL build typing_tool"; cat "$scratch/build.log"; exit 2; }

same=0; different=0; unsup_parse=0; unsup_typing=0
for src in "$here"/corpus/task2_integers/*.c "$here"/corpus/task3_operators/*.c "$here"/ref/tests/*.c; do
  [ -f "$src" ] || continue
  name=$(echo "$src" | sed "s|$here/||")
  timeout 30 "$scratch/tu" < "$src" > "$scratch/tree.txt" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ]; then unsup_parse=$((unsup_parse + 1)); continue; fi
  if [ "$rc" -ne 0 ]; then different=$((different + 1)); echo "FAIL parser status $rc $name"; continue; fi
  timeout 30 "$scratch/typing" < "$scratch/tree.txt" > "$scratch/mine.txt" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ]; then unsup_typing=$((unsup_typing + 1)); continue; fi
  if [ "$rc" -ne 0 ]; then different=$((different + 1)); echo "FAIL typing status $rc $name"; continue; fi
  "$symref" "$src" | awk '
    /^functions$/ { t = 1; next }
    t && /^func / { skip = ($0 ~ / decl /); if (!skip) { print "func " $2; } next }
    t && skip { next }
    t && /^  (param|local) / { next }
    t { print }' > "$scratch/want.txt"
  if cmp -s "$scratch/want.txt" "$scratch/mine.txt"; then
    same=$((same + 1))
  else
    different=$((different + 1)); echo "DIFF $name"; diff "$scratch/want.txt" "$scratch/mine.txt" | head -10
  fi
done
# the shaped group: typing_tests/*.c, the same check through the parser: the parser gives the typed tree (conversions
# included), the typing adds the categories, and the result must equal the dump. These cover char, short, unsigned and
# long operands
s_same=0; s_diff=0; s_unsup=0
normalize() {
  awk '
    /^functions$/ { t = 1; next }
    t && /^func / { skip = ($0 ~ / decl /); if (!skip) { print "func " $2; } next }
    t && skip { next }
    t && /^  (param|local) / { next }
    t { print }' "$1"
}
for src in "$here"/typing_tests/*.c; do
  [ -f "$src" ] || continue
  name=$(echo "$src" | sed "s|$here/||")
  "$symref" "$src" > "$scratch/full.txt" 2> "$scratch/err"
  timeout 30 "$scratch/tu" < "$src" > "$scratch/shaped.txt" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ]; then s_unsup=$((s_unsup + 1)); echo "UNSUPPORTED $name"; continue; fi
  if [ "$rc" -ne 0 ]; then s_diff=$((s_diff + 1)); echo "FAIL parser status $rc $name"; continue; fi
  timeout 30 "$scratch/typing" < "$scratch/shaped.txt" > "$scratch/mine.txt" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ]; then s_unsup=$((s_unsup + 1)); echo "UNSUPPORTED $name"; continue; fi
  if [ "$rc" -ne 0 ]; then s_diff=$((s_diff + 1)); echo "FAIL typing status $rc $name"; continue; fi
  normalize "$scratch/full.txt" > "$scratch/want.txt"
  if cmp -s "$scratch/want.txt" "$scratch/mine.txt"; then
    s_same=$((s_same + 1))
  else
    s_diff=$((s_diff + 1)); echo "DIFF shaped $name"; diff "$scratch/want.txt" "$scratch/mine.txt" | head -12
  fi
done
echo "shaped (typing_tests): same=$s_same different=$s_diff unsupported=$s_unsup"
echo "typing: same=$same different=$different unsupported=$((unsup_parse + unsup_typing)) (parser $unsup_parse, typing $unsup_typing)"
[ "$different" -eq 0 ] && [ "$s_diff" -eq 0 ]
