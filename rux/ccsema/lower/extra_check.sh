#!/bin/sh
# rux/ccsema/lower/extra_check.sh: compile every tests/*.c with the ccdriver at -O0 and -O1 and with the FTLC
# reference, compare exit status and stdout. Covers varargs definitions with stdarg.h, long long arithmetic, enums in
# switch, function pointer tables, static initializers with addresses and non-literal printf.
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../../.." && pwd)
RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
FTLC=${FTLC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2}
export RUL_LANG TMPDIR
scratch=$(mktemp -d "$TMPDIR/lower-extra.XXXXXX") || exit 2
trap 'rm -rf "$scratch"' EXIT HUP INT TERM
ok=0; bad=0
for src in "$here"/tests/*.c; do
  [ -f "$src" ] || continue
  base=$(basename "$src" .c)
  for opt in -O0 -O1; do
    out="$scratch/$base$opt"
    if ! timeout 180 sh "$root/rux/ccdriver/ftlc-rux.sh" "$src" -o "$out" "$opt" > "$scratch/log" 2>&1; then
      bad=$((bad + 1)); echo "FAIL $base$opt build: $(head -c 200 "$scratch/log")"; continue
    fi
    "$out" > "$scratch/got" 2>&1; grc=$?
    if ! FTLC_NOCACHE=1 timeout 180 "$FTLC" -o "$out.ref" "$src" "$opt" > "$scratch/log" 2>&1; then
      bad=$((bad + 1)); echo "FAIL $base$opt ftlc build"; continue
    fi
    "$out.ref" > "$scratch/want" 2>&1; wrc=$?
    if [ "$grc" -ne "$wrc" ] || ! cmp -s "$scratch/got" "$scratch/want"; then
      bad=$((bad + 1)); echo "FAIL $base$opt exit $grc want $wrc"
    else
      ok=$((ok + 1))
    fi
  done
done
echo "lower extra: $ok passed, $bad failed"
[ "$bad" -eq 0 ]
