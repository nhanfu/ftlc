#!/bin/sh
# rux/ccast/check.sh: builds the programs on the modules of rux/ccast and runs the checks of the C parsers.
#
#   usage: check.sh
#   RUXC     the ruxc to build with (default: the ruxc-fast checkout)
#   RUL_LANG the Rux checkout that ccparse/expr/check.sh and ccparse/decl/check.sh build with (same default)
#   TMPDIR   a private directory for the builds (default /tmp)
#
# Steps: build tu, expr, stmt and decl; the expression tests (ccparse/expr/check.sh); the corpus with the whole
# translation unit program (ccparse-corpus/run.sh on the tu build; exit 3 is the unsupported files, not a failure);
# the declaration check (ccparse/decl/check.sh). The statement program has no check of its own: use
# ccparse-report/run_report.sh for it.
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/.." && pwd)
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
export RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
scratch=${TMPDIR:-/tmp}/ccast-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
for p in ccast/tu ccparse/expr/expr ccparse/stmt/stmt ccparse/decl/decl; do
  name=$(basename "$p")
  timeout 900 "$ruxc" --lib="$rux" "$rux/$p.rux" "$scratch/$name" > "$scratch/build.log" 2>&1 \
    || { echo "FAIL build $p"; cat "$scratch/build.log"; exit 2; }
done
echo "built: tu expr stmt decl"
test_fail=0
for src in "$here"/tests/*.c; do
  [ -f "$src" ] || continue
  name=$(basename "$src" .c)
  case $name in
    reject-*)
      "$scratch/tu" < "$src" > "$scratch/$name.out" 2>/dev/null
      st=$?
      if [ "$st" -ne 3 ] || [ -s "$scratch/$name.out" ]; then
        echo "FAIL ccast test $name (want status 3, no output; got $st)"
        test_fail=$((test_fail + 1))
      fi
      ;;
    *)
      "$scratch/tu" < "$src" > "$scratch/$name.out" 2>/dev/null
      cmp -s "$scratch/$name.out" "$here/tests/$name.expected" || { echo "FAIL ccast test $name"; test_fail=$((test_fail + 1)); }
      ;;
  esac
done
echo "ccast tests: $test_fail failed"
sh "$rux/ccparse/expr/check.sh" > "$scratch/expr.txt" 2>&1; expr_st=$?
tail -n 1 "$scratch/expr.txt"
sh "$rux/ccparse-corpus/run.sh" "$scratch/tu" > "$scratch/corpus.txt" 2>&1; tu_st=$?
tail -n 1 "$scratch/corpus.txt"
sh "$rux/ccparse/decl/check.sh" > "$scratch/decl.txt" 2>&1; decl_st=$?
tail -n 1 "$scratch/decl.txt"
echo "expr check: $expr_st, corpus with tu: $tu_st, decl check: $decl_st, ccast test fail: $test_fail"
[ "$test_fail" -eq 0 ] && [ "$expr_st" -eq 0 ] && [ "$tu_st" -ne 1 ] && [ "$tu_st" -ne 2 ] && [ "$decl_st" -ne 1 ] && [ "$decl_st" -ne 2 ]
