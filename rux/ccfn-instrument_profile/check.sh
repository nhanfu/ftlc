#!/bin/sh
# check.sh: -fprofile-generate. The instrumented programs print what the plain ones do, and two runs leave the counts
# of both in the profile.
here=$(cd "$(dirname "$0")" && pwd)
driver="$here/../ccdriver/ftlc-rux.sh"
scratch=$(mktemp -d "${TMPDIR:-/tmp}/profile-check.XXXXXX") || exit 2
trap 'rm -rf "$scratch"' EXIT
ok=0; bad=0

cat > "$scratch/a.c" <<'EOS'
#include <stdio.h>
int helper(int);
int main(void) { int s = 0; for (int i = 0; i < 10; i++) s += helper(i); printf("%d\n", s); return 0; }
EOS
cat > "$scratch/b.c" <<'EOS'
#include <stdlib.h>
static int square(int x) { return x * x; }
int helper(int i) { if (i == 9) exit(3); return square(i); }
EOS

# the counters of the profile $1, one unit after another
counts() {
  python3 -I - "$1" <<'EOS'
import struct, sys
d = open(sys.argv[1], 'rb').read()
at, out = 0, []
while at < len(d):
    line = d.index(b'\n', at)
    head = d[at:line].split()
    n = int(head[-1])
    body = at + (line + 1 - at + 7) // 8 * 8
    out.append(list(struct.unpack('<%dQ' % n, d[body:body + 8 * n])))
    at = body + 8 * n
print(sorted(out))
EOS
}

expect() {
  if [ "$2" = "$3" ]; then ok=$((ok + 1)); else bad=$((bad + 1)); echo "FAIL $1: got $2, expected $3"; fi
}

for o in -O0 -O1; do
  ( cd "$scratch" && sh "$driver" $o -fprofile-generate a.c b.c -o two$o > build.log 2>&1 ) ||
    { bad=$((bad + 1)); echo "FAIL build $o"; cat "$scratch/build.log"; continue; }
  "$scratch/two$o"; expect "exit status $o" $? 3
  expect "one run $o" "$(counts "$scratch/two$o.ftlprof")" "[[1, 10, 9, 0], [9, 10, 1, 9]]"
  "$scratch/two$o"
  expect "two runs $o" "$(counts "$scratch/two$o.ftlprof")" "[[2, 20, 18, 0], [18, 20, 2, 18]]"
  FTLC_PROFILE="$scratch/env$o.prof" "$scratch/two$o"
  expect "FTLC_PROFILE $o" "$(counts "$scratch/env$o.prof")" "[[1, 10, 9, 0], [9, 10, 1, 9]]"
  # objects compiled apart and linked without the option: the profile goes beside the executable
  ( cd "$scratch" && sh "$driver" $o -fprofile-generate -c a.c -o a.o > build.log 2>&1 &&
    sh "$driver" $o -fprofile-generate -c b.c -o b.o >> build.log 2>&1 && sh "$driver" a.o b.o -o sep$o >> build.log 2>&1 ) ||
    { bad=$((bad + 1)); echo "FAIL separate build $o"; cat "$scratch/build.log"; continue; }
  "$scratch/sep$o"
  expect "separate objects $o" "$(counts "$scratch/sep$o.ftlprof")" "[[1, 10, 9, 0], [9, 10, 1, 9]]"
done

echo "instrument_profile: $ok passed, $bad failed"
[ "$bad" -eq 0 ]
