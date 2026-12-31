#!/bin/sh
# rux/ccsema/cxx_check.sh: checks the ported C++ path (rux/ccsema/lower/lower_cxx.rux) against lower-ref on the
# C++ corpus.  Programs are preprocessed with rux/pp in C++ mode.  The IR is compared after renumbering value ids
# and normalizing runtime string ordinals (FTLC assigns those in a helper-use order).  Unsupported inputs must be
# refused with status 3 and no output.
#
# usage: cxx_check.sh
#   RUXC, LOWER_REF, TMPDIR as in the other checks.
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/.." && pwd)
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
ref=${LOWER_REF:-/home/nhanjs/projects/ftlc-oc/_run/lower-ref}
scratch=${TMPDIR:-/tmp}/cxx-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$ruxc" --lib="$rux" "$rux/pp/pp.rux" "$scratch/pp" > "$scratch/build.log" 2>&1 || { echo "FAIL build pp"; cat "$scratch/build.log"; exit 2; }
timeout 900 "$ruxc" --lib="$rux" "$rux/ccsema/lower/lower_cxx.rux" "$scratch/lower" > "$scratch/build.log" 2>&1 || { echo "FAIL build lower_cxx"; cat "$scratch/build.log"; exit 2; }
norm() {
  awk -f "$rux/ccsema/corpus/renum.awk" "$1" | sed -E 's/StrAddr #[0-9]+/StrAddr #S/g'
}
pass=0; fail=0; uns=0
for f in "$here"/cxx_corpus/*.cpp; do
  [ -f "$f" ] || continue
  b=$(basename "$f" .cpp)
  "$scratch/pp" --predef "$rux/ccast/inc/predef-cpp.txt" -I "$here/cxx_corpus" -I "$rux/ccast/inc" \
    -I /usr/include/x86_64-linux-gnu -I /usr/include "$f" > "$scratch/u.i" 2> "$scratch/err" || { echo "FAIL $b pp"; fail=$((fail+1)); continue; }
  timeout 30 "$scratch/lower" < "$scratch/u.i" > "$scratch/got" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 0 ]; then echo "FAIL $b lower status $rc"; fail=$((fail+1)); continue; fi
  timeout 60 "$ref" "$f" > "$scratch/want" 2> "$scratch/err" || { echo "FAIL $b lower-ref"; fail=$((fail+1)); continue; }
  if cmp -s "$scratch/got" "$scratch/want" || [ "$(norm "$scratch/got")" = "$(norm "$scratch/want")" ]; then
    pass=$((pass+1)); echo "ok $b"
  else
    echo "DIFF $b"
    norm "$scratch/want" > "$scratch/want.n"
    norm "$scratch/got" > "$scratch/got.n"
    diff -u "$scratch/want.n" "$scratch/got.n" | head -20
    fail=$((fail+1))
  fi
done
for f in "$here"/cxx_corpus/unsupported/*.cpp; do
  [ -f "$f" ] || continue
  b=$(basename "$f" .cpp)
  "$scratch/pp" --predef "$rux/ccast/inc/predef-cpp.txt" -I "$rux/ccast/inc" \
    -I /usr/include/x86_64-linux-gnu -I /usr/include "$f" > "$scratch/u.i" 2> "$scratch/err" || { echo "FAIL $b pp"; fail=$((fail+1)); continue; }
  timeout 30 "$scratch/lower" < "$scratch/u.i" > "$scratch/got" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ] && [ ! -s "$scratch/got" ]; then uns=$((uns+1)); echo "rejected $b (exit 3)"; else echo "FAIL $b expected status 3 with no output, got $rc"; fail=$((fail+1)); fi
done
echo "cxx: $pass passed, $uns rejected, $fail failed"
[ "$fail" -eq 0 ]
