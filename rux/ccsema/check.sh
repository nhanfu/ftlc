#!/bin/sh
# rux/ccsema/check.sh: checks the shared module ccsema.model and the adapter ccsema.adapter (which parses with rux/ccast).
#
# 1. For every rux/ccparse-corpus/corpus/*.c that the C parser covers (status 0 from tree): the tree part of the output
#    (the lines before `; types`) equals rux/ccparse-corpus/expected/NAME.expected byte for byte; and a second run on the
#    same input gives the same bytes. Inputs the parser does not cover (status 3) are counted as unsupported.
# 2. A few inputs the parser must reject: status 3 and nothing printed.
# 3. selftest.rux: the symbol, scope and constructor functions give the values worked out by hand.
# 4. ldouble/*.c, preprocessed with rux/pp and lowered: the IR equals ldouble/NAME.expected.
#
# usage: check.sh            (RUXC is the ruxc to build with; TMPDIR is a private scratch directory)
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/.." && pwd)
corpus="$rux/ccparse-corpus"
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
scratch=${TMPDIR:-/tmp}/ccsema-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT

timeout 900 "$ruxc" --lib="$rux" "$here/tree.rux" "$scratch/tree" > "$scratch/build.log" 2>&1 || { echo "FAIL build tree.rux"; cat "$scratch/build.log"; exit 2; }

ok=0; rejected=0; unsupported=0; bad=0

# the tree part of a file: the lines before the first `; types` line
tree_part() {
  awk '/^; types$/ { exit } { print }' "$1"
}

for src in "$corpus"/corpus/*.c; do
  [ -f "$src" ] || continue
  name=$(basename "$src" .c)
  timeout 30 "$scratch/tree" < "$src" > "$scratch/out1" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ]; then unsupported=$((unsupported + 1)); continue; fi
  if [ "$rc" -ne 0 ]; then bad=$((bad + 1)); echo "FAIL tree status $rc on $name"; continue; fi
  tree_part "$scratch/out1" > "$scratch/tree1"
  if ! cmp -s "$scratch/tree1" "$corpus/expected/$name.expected"; then
    bad=$((bad + 1)); echo "FAIL tree differs from expected: $name"; continue
  fi
  timeout 30 "$scratch/tree" < "$src" > "$scratch/out2" 2> "$scratch/err"
  if ! cmp -s "$scratch/out1" "$scratch/out2"; then
    bad=$((bad + 1)); echo "FAIL second run differs: $name"; continue
  fi
  ok=$((ok + 1))
done

# inputs the parser must reject
reject() {
  printf '%s\n' "$1" > "$scratch/bad.c"
  timeout 30 "$scratch/tree" < "$scratch/bad.c" > "$scratch/bad.out" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 3 ] || [ -s "$scratch/bad.out" ]; then
    bad=$((bad + 1)); echo "FAIL not rejected ($2): status $rc"
  else
    rejected=$((rejected + 1))
  fi
}
reject 'int main(void) { return 1 +; }' 'syntax error'
reject 'int main(void) { return y; }' 'undeclared name'
reject 'struct S { int x; }; int main(void) { return sizeof(struct T); }' 'unknown struct tag'
reject 'struct S { int x; }; int main(void) { struct S s; return s.y; }' 'unknown member'

# the symbol table, scopes and constructors
timeout 900 "$ruxc" --lib="$rux" "$here/selftest.rux" "$scratch/selftest" > "$scratch/build.log" 2>&1 || { echo "FAIL build selftest.rux"; cat "$scratch/build.log"; exit 2; }
printf 'a' | timeout 30 "$scratch/selftest" > "$scratch/self.out" 2> "$scratch/err"
rc=$?
printf '0\n-1\n1\n1\n0\n12\n12\n13\n14\n2\n6\n12\n10\n8\n' > "$scratch/self.want"
if [ "$rc" -eq 0 ] && cmp -s "$scratch/self.out" "$scratch/self.want"; then
  ok=$((ok + 1))
else
  bad=$((bad + 1)); echo "FAIL selftest (status $rc)"; diff "$scratch/self.want" "$scratch/self.out" | head
fi

# long double: rux/ccast/inc/ldouble.h declares it as a 16-byte struct and the operators as calls to __ftl_ld_*.
# The IR of each rux/ccsema/ldouble/*.c equals NAME.expected (constants there were checked against gcc, and the call
# sequences against FTLC).
timeout 900 "$ruxc" --lib="$rux" "$rux/pp/pp.rux" "$scratch/pp" > "$scratch/build.log" 2>&1 || { echo "FAIL build pp.rux"; cat "$scratch/build.log"; exit 2; }
timeout 900 "$ruxc" --lib="$rux" "$here/lower/lower.rux" "$scratch/lower" > "$scratch/build.log" 2>&1 || { echo "FAIL build lower.rux"; cat "$scratch/build.log"; exit 2; }
for src in "$here"/ldouble/*.c; do
  [ -f "$src" ] || continue
  name=$(basename "$src" .c)
  if "$scratch/pp" --predef "$rux/ccast/inc/predef-c.txt" -I "$rux/ccast/inc" "$src" > "$scratch/ld.pp" 2> "$scratch/err" && sed '/^#/d' "$scratch/ld.pp" > "$scratch/ld.i" &&
     timeout 30 "$scratch/lower" < "$scratch/ld.i" > "$scratch/ld.ir" 2> "$scratch/err" &&
     cmp -s "$scratch/ld.ir" "$here/ldouble/$name.expected"; then
    ok=$((ok + 1))
  else
    bad=$((bad + 1)); echo "FAIL long double: $name"; head -3 "$scratch/err"
  fi
done

# an initializer of a struct of more than 1024 members stores the last one at its own offset
awk 'BEGIN { printf "struct s {"; for (i = 0; i < 1500; i++) printf " int m%d;", i; printf " };\nint main(void) { struct s g = {";
             for (i = 0; i < 1500; i++) printf " %d,", i + 5; print " }; return g.m1499; }" }' > "$scratch/big.c"
if timeout 60 "$scratch/lower" < "$scratch/big.c" > "$scratch/big.ir" 2> "$scratch/err" &&
   grep -A1 'Add %[0-9]*, 5996$' "$scratch/big.ir" | grep -q 'Store.i32 %[0-9]*, 1504$'; then
  ok=$((ok + 1))
else
  bad=$((bad + 1)); echo "FAIL initializer of a large struct"; head -3 "$scratch/err"
fi

# more derived types and struct types than the old tables held (1024 and 63) lower
awk 'BEGIN { for (i = 0; i < 1000; i++) printf "struct s%d { int a; struct s%d *next; }; static int (*f%d)(struct s%d *, const struct s%d *);\n", i, i, i, i, i
             print "int main(void) { struct s999 v = { 1, &v }; return (int)sizeof(struct s999 *) + v.next->a; }" }' > "$scratch/types.c"
if timeout 300 "$scratch/lower" < "$scratch/types.c" > "$scratch/types.ir" 2> "$scratch/err"; then
  ok=$((ok + 1))
else
  bad=$((bad + 1)); echo "FAIL many types"; head -3 "$scratch/err"
fi

# a unit of 1900 functions lowers: its tokens, parser nodes, symbols and types are more than the old tables held
awk 'BEGIN { print "struct s { int a; int (*f)(struct s *, const char *); };"
             for (i = 0; i < 1900; i++) printf "static int f%d(struct s *p, int x) { const char *msg = \"f%d\"; int i, u0, u1, u2, u3, t = %d; for (i = 0; i < x; i++) t += p->a * i + msg[0]; if (p->f) t += p->f(p, msg); return t; }\n", i, i, i
             printf "int main(void) { struct s v = { 1, 0 }; int t = 0;"
             for (i = 0; i < 1900; i++) printf " t += f%d(&v, 2);", i
             print " return t; }" }' > "$scratch/funcs.c"
if timeout 300 "$scratch/lower" < "$scratch/funcs.c" > "$scratch/funcs.ir" 2> "$scratch/err" &&
   [ "$(grep -c '^func ' "$scratch/funcs.ir")" = 1901 ]; then
  ok=$((ok + 1))
else
  bad=$((bad + 1)); echo "FAIL many functions"; head -3 "$scratch/err"
fi

# a unit with thousands of struct members (more than fit the old member tables) lowers
awk 'BEGIN { for (s = 0; s < 4; s++) { printf "struct s%d {", s; for (i = 0; i < 1900; i++) printf " int m%d;", i; printf " } v%d;\n", s }
             print "int main(void) { v3.m1899 = 1; return v0.m0 + v3.m1899; }" }' > "$scratch/many.c"
if timeout 60 "$scratch/lower" < "$scratch/many.c" > "$scratch/many.ir" 2> "$scratch/err" && grep -q 'Add .*, 7596$' "$scratch/many.ir"; then
  ok=$((ok + 1))
else
  bad=$((bad + 1)); echo "FAIL many struct members"; head -3 "$scratch/err"; head -20 "$scratch/many.ir"
fi

echo "ccsema: $ok passed (corpus trees, a second run, selftest, long double IR, large units), $rejected inputs rejected, $unsupported corpus files unsupported (status 3), $bad failed"
[ "$bad" -eq 0 ]
