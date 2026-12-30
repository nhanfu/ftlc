#!/bin/sh
# rux/ccsema/check.sh: checks the shared module ccsema.model through its program tree.rux and the adapter ccsema.adapter.
#
# For every rux/ccparse-corpus/corpus/*.c that rux/ccparse/decl/decl.rux accepts (its output is the ccparse tree T):
#   1. tree < T gives D with status 0, and the first lines of D (the tree) are T byte for byte (the round trip);
#   2. the tree of D (the first lines of D, the types, symbols and annotations removed) read again gives D again
#      byte for byte (the same bytes for the same input);
#   3. T equals the expected AST of the corpus (rux/ccparse-corpus/expected/NAME.expected), which is ccparse's own check.
# Inputs the decl parser does not accept (status 3) are counted as unsupported and skipped. The program's own
# rejections are checked on a few malformed trees: each must give status 3 and print nothing.
#
# usage: check.sh            (RUXC is the ruxc to build with; TMPDIR is a private scratch directory)
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/.." && pwd)
corpus="$rux/ccparse-corpus"
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
scratch=${TMPDIR:-/tmp}/ccsema-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT

timeout 900 "$ruxc" "$rux/ccparse/decl/decl.rux" "$scratch/decl" > "$scratch/build.log" 2>&1 || { echo "FAIL build ccparse decl"; cat "$scratch/build.log"; exit 2; }
timeout 900 "$ruxc" --lib="$rux" "$here/tree.rux" "$scratch/tree" > "$scratch/build.log" 2>&1 || { echo "FAIL build ccsema tree.rux"; cat "$scratch/build.log"; exit 2; }

ok=0; rejected=0; unsupported=0; bad=0
for src in "$corpus"/corpus/*.c; do
  [ -f "$src" ] || continue
  name=$(basename "$src" .c)
  timeout 30 "$scratch/decl" < "$src" > "$scratch/t.tree" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ]; then unsupported=$((unsupported + 1)); continue; fi
  if [ "$rc" -ne 0 ]; then bad=$((bad + 1)); echo "FAIL decl $name (status $rc)"; continue; fi
  if ! cmp -s "$scratch/t.tree" "$corpus/expected/$name.expected"; then
    bad=$((bad + 1)); echo "FAIL ccparse output differs from expected: $name"; continue
  fi
  n=$(wc -l < "$scratch/t.tree")
  timeout 30 "$scratch/tree" < "$scratch/t.tree" > "$scratch/d1" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 0 ]; then bad=$((bad + 1)); echo "FAIL tree status $rc on $name"; continue; fi
  head -n "$n" "$scratch/d1" > "$scratch/round"
  if ! cmp -s "$scratch/round" "$scratch/t.tree"; then
    bad=$((bad + 1)); echo "FAIL round trip $name"; continue
  fi
  head -n "$n" "$scratch/d1" > "$scratch/t2.tree"
  timeout 30 "$scratch/tree" < "$scratch/t2.tree" > "$scratch/d2" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 0 ]; then bad=$((bad + 1)); echo "FAIL second run status $rc on $name"; continue; fi
  if ! cmp -s "$scratch/d1" "$scratch/d2"; then
    bad=$((bad + 1)); echo "FAIL second run differs $name"; continue
  fi
  ok=$((ok + 1))
done

# malformed trees: status 3 and no output
reject() {
  printf "$1" > "$scratch/bad.tree"
  timeout 30 "$scratch/tree" < "$scratch/bad.tree" > "$scratch/bad.out" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 3 ] || [ -s "$scratch/bad.out" ]; then
    bad=$((bad + 1)); echo "FAIL not rejected ($2): status $rc"
  else
    rejected=$((rejected + 1))
  fi
}
reject 'Bogus\n' 'unknown kind'
reject 'func f\n   Block\n' 'odd indentation'
reject 'func f\n    Block\n' 'depth jump'
reject 'func f\n  Int 1x\n' 'bad number'
reject 'func f\n  Var x : nosuchtype\n' 'unknown type'
reject 'func f\n  Block\n      Int 1\n' 'depth jump of two'

# derived types: ptr is one record however many times it is named; array, struct and func are records of their own
printf 'func main\n  Block\n    Return\n      Add : int\n        Var p : ptr\n        Var q : ptr\n        Var a : array\n        Var s : struct\n        Var f : func\n' > "$scratch/derived.tree"
timeout 30 "$scratch/tree" < "$scratch/derived.tree" > "$scratch/derived.out" 2> "$scratch/err"
rc=$?
if [ "$rc" -eq 0 ] && grep -q '^type 12 ptr size 8 align 8 signed 0$' "$scratch/derived.out" \
   && [ "$(grep -c '^type 12 ' "$scratch/derived.out")" -eq 1 ] \
   && grep -q '^type 13 array size 0 ' "$scratch/derived.out" && grep -q '^type 14 struct ' "$scratch/derived.out" \
   && grep -q '^type 15 func ' "$scratch/derived.out"; then
  ok=$((ok + 1))
else
  bad=$((bad + 1)); echo "FAIL derived types (status $rc)"
fi

# the API: symbols, scopes, constructors. Input "a"; the values were worked out by hand (see selftest.rux).
timeout 900 "$ruxc" --lib="$rux" "$here/selftest.rux" "$scratch/selftest" > "$scratch/build.log" 2>&1 || { echo "FAIL build selftest.rux"; cat "$scratch/build.log"; exit 2; }
printf 'a' | timeout 30 "$scratch/selftest" > "$scratch/self.out" 2> "$scratch/err"
rc=$?
printf '0\n-1\n1\n1\n0\n12\n12\n13\n14\n2\n6\n12\n10\n8\n' > "$scratch/self.want"
if [ "$rc" -eq 0 ] && cmp -s "$scratch/self.out" "$scratch/self.want"; then
  ok=$((ok + 1))
else
  bad=$((bad + 1)); echo "FAIL selftest (status $rc)"; diff "$scratch/self.want" "$scratch/self.out" | head
fi

echo "ccsema: $ok passed (round trips, malformed inputs, derived types, API), $rejected malformed trees rejected, $unsupported unsupported (status 3 from the decl parser), $bad failed"
[ "$bad" -eq 0 ]
