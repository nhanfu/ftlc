#!/bin/sh
# Checks the IR-pass reference tool against stored FTLC-derived snapshots.
# usage: check.sh [IRPASS_REF_BINARY]   (or set IRPASS_REF)
# The binary is compared byte for byte with tests/expected/<pass>.{before,after}.ir,
# with the default two-section output split back into before/after, and the
# tool's IR text is optionally read and reprinted by rux/ccir when RUL_LANG is set.
here=$(cd "$(dirname "$0")" && pwd)
bin=${IRPASS_REF:-${1:-$here/../../../_run/irpass-ref}}
scratch=${TMPDIR:-/tmp}/ccir-ref-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
fail=0
stored_b=0; stored_a=0; changed=0; default_ok=0; rejected=0; roundtrip=0
say_fail() { fail=$((fail + 1)); echo "FAIL $*"; }

if [ ! -x "$bin" ]; then
    echo "FAIL no executable: $bin" >&2
    exit 1
fi

ccir=
if [ -n "${RUL_LANG:-}" ] && [ -x "$RUL_LANG/rux/build/ruxc" ] && [ -f "$here/../ccir/ccir.rux" ]; then
    ccir="$scratch/ccir"
    if ! timeout 300 "$RUL_LANG/rux/build/ruxc" "$here/../ccir/ccir.rux" "$ccir" >"$scratch/ccir.err" 2>&1; then
        say_fail "build rux/ccir"
        ccir=
    fi
fi

# --list must contain every primary pass name.
timeout 60 "$bin" --list > "$scratch/list" 2>"$scratch/err"
rc=$?
[ "$rc" -eq 0 ] || say_fail "--list status $rc"
for p in lvn simplify branches jumpthread switch ifconvert extend constants memory; do
    if ! awk -v p="$p" '$1 == p { found = 1 } END { exit found ? 0 : 1 }' "$scratch/list"; then
        say_fail "--list lacks $p"
    fi
done

for p in lvn simplify branches jumpthread switch ifconvert extend constants memory; do
    src="$here/tests/$p.c"
    exp_b="$here/tests/expected/$p.before.ir"
    exp_a="$here/tests/expected/$p.after.ir"
    b="$scratch/$p.before.ir"
    a="$scratch/$p.after.ir"

    timeout 60 "$bin" "$p" "$src" --before > "$b" 2>"$scratch/err"
    rc=$?
    if [ "$rc" -eq 0 ] && cmp -s "$b" "$exp_b"; then
        stored_b=$((stored_b + 1))
    else
        say_fail "before $p (status $rc)"
    fi
    timeout 60 "$bin" "$p" "$src" --after > "$a" 2>"$scratch/err"
    rc=$?
    if [ "$rc" -eq 0 ] && cmp -s "$a" "$exp_a"; then
        stored_a=$((stored_a + 1))
    else
        say_fail "after $p (status $rc)"
    fi
    if [ -s "$b" ] && [ -s "$a" ] && ! cmp -s "$b" "$a"; then
        changed=$((changed + 1))
    else
        say_fail "did not change IR: $p"
    fi

    timeout 60 "$bin" "$p" "$src" > "$scratch/both" 2>"$scratch/err"
    rc=$?
    rm -f "$scratch/split.before" "$scratch/split.after"
    awk -v p="$p" -v b="$scratch/split.before" -v a="$scratch/split.after" '
        index($0, "===== BEFORE " p " ") == 1 { state = 1; next }
        index($0, "===== AFTER " p " ") == 1 { state = 2; next }
        state == 1 { print > b }
        state == 2 { print > a }
    ' "$scratch/both"
    if [ "$rc" -eq 0 ] && cmp -s "$scratch/split.before" "$exp_b" \
        && cmp -s "$scratch/split.after" "$exp_a"; then
        default_ok=$((default_ok + 1))
    else
        say_fail "default both $p (status $rc)"
    fi

    if [ -n "$ccir" ]; then
        for f in "$b" "$a"; do
            timeout 60 "$ccir" < "$f" > "$scratch/rt" 2>"$scratch/err"
            rc=$?
            if [ "$rc" -eq 0 ] && cmp -s "$scratch/rt" "$f"; then
                roundtrip=$((roundtrip + 1))
            else
                say_fail "ccir roundtrip $f (status $rc)"
            fi
        done
    fi
done

# Unsupported inputs must fail with a distinct status and no stdout.
timeout 60 "$bin" no_such_pass "$here/tests/lvn.c" > "$scratch/out" 2>"$scratch/err"
rc=$?
if [ "$rc" -eq 2 ] && [ ! -s "$scratch/out" ]; then rejected=$((rejected + 1)); else say_fail "unknown pass status $rc"; fi
timeout 60 "$bin" lvn "$here/tests/lvn.c" -E > "$scratch/out" 2>"$scratch/err"
rc=$?
if [ "$rc" -eq 3 ] && [ ! -s "$scratch/out" ]; then rejected=$((rejected + 1)); else say_fail "unsupported option status $rc"; fi
timeout 60 "$bin" lvn > "$scratch/out" 2>"$scratch/err"
rc=$?
if [ "$rc" -eq 2 ] && [ ! -s "$scratch/out" ]; then rejected=$((rejected + 1)); else say_fail "usage status $rc"; fi

if [ -n "$ccir" ]; then
    echo "ccir-ref: $stored_b stored before, $stored_a stored after, $changed changed, $default_ok default split, $rejected rejected, $roundtrip ccir roundtrips, $fail failed"
else
    echo "ccir-ref: $stored_b stored before, $stored_a stored after, $changed changed, $default_ok default split, $rejected rejected, $fail failed"
fi
[ "$fail" -eq 0 ]
