#!/bin/sh
# Checks the lowering-only reference tool against stored snapshots and a few
# properties that do not depend on the snapshots.
# usage: check.sh [LOWER_REF_BINARY]     (or set LOWER_REF)
#        REGEN=1 check.sh [LOWER_REF_BINARY]   rewrites tests/expected/*.ir
# Each tests/<name>.c is lowered with the default options and compared byte for
# byte with tests/expected/<name>.ir.  The snapshots are not hand-written: they
# come from the tool itself, so review them when they are first made.
here=$(cd "$(dirname "$0")" && pwd)
bin=${LOWER_REF:-${1:-$here/../../../../_run/lower-ref}}
scratch=${TMPDIR:-/tmp}/lower-ref-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
fail=0; same=0
say_fail() { fail=$((fail + 1)); echo "FAIL $*"; }

if [ ! -x "$bin" ]; then
    echo "FAIL no executable: $bin" >&2
    exit 2
fi

for src in "$here"/tests/*.c; do
    name=$(basename "$src" .c)
    exp="$here/tests/expected/$name.ir"
    out="$scratch/$name.ir"
    timeout 120 "$bin" "$src" > "$out" 2>"$scratch/err"
    rc=$?
    if [ "$rc" -ne 0 ]; then
        say_fail "$name: status $rc"; continue
    fi
    if [ -n "$REGEN" ]; then
        mkdir -p "$here/tests/expected" && cp "$out" "$exp"
        echo "wrote tests/expected/$name.ir"
        continue
    fi
    if [ ! -f "$exp" ]; then
        say_fail "$name: no snapshot (run with REGEN=1)"; continue
    fi
    if cmp -s "$out" "$exp"; then
        same=$((same + 1))
    else
        say_fail "$name: differs from tests/expected/$name.ir"
    fi
done

# Property: the default output has main, and --all prints at least as many functions.
sum="$here/tests/sum.c"
timeout 120 "$bin" "$sum" > "$scratch/def" 2>/dev/null
grep -q '^func main(' "$scratch/def" || say_fail "default output lacks func main"
timeout 120 "$bin" "$sum" --all > "$scratch/all" 2>/dev/null
d=$(grep -c '^func ' "$scratch/def"); a=$(grep -c '^func ' "$scratch/all")
[ "$a" -ge "$d" ] || say_fail "--all printed fewer functions ($a < $d)"

# Property: a library call is not printed by default (it is a runtime function).
rc_src="$here/tests/runtime_call.c"
timeout 120 "$bin" "$rc_src" > "$scratch/rc" 2>/dev/null
grep -q '^func printf(' "$scratch/rc" && say_fail "default output prints runtime function printf"

# Unsupported options exit 3 with nothing on stdout; no source exits 2.
timeout 60 "$bin" "$sum" -E > "$scratch/o" 2>/dev/null; rc=$?
[ "$rc" -eq 3 ] && [ ! -s "$scratch/o" ] || say_fail "-E status $rc"
timeout 60 "$bin" > "$scratch/o" 2>/dev/null; rc=$?
[ "$rc" -eq 2 ] && [ ! -s "$scratch/o" ] || say_fail "no-argument status $rc"

if [ -n "$REGEN" ]; then exit 0; fi
echo "lower-ref: $same snapshots same, $fail failed"
[ "$fail" -eq 0 ]
