#!/bin/sh
# Tests of cclint against FTLC's own diagnostics.
#   usage: check.sh [FILE.c...]   (default: tests/*.c)
# A file with preprocessor lines other than #include is read through ccpp (pp/build.sh), with the macros FTLC
# predefines when FTLC is set.
# RUL_LANG is the built Rux checkout. With FTLC set to an ftlc binary, each file is compiled with
# `ftlc --all-warnings -Wall -Wextra` and the diagnostics of the checks cclint has are compared: first the header
# lines (place, message, flag), then the whole rendered blocks. ccdiag cannot draw the preview of a fix, so for
# -Wparentheses the lines after the help line are left out of the block comparison. Without FTLC, the output is
# compared with tests/NAME.expected. Scratch files go to $TMPDIR.
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/.." && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/cclint-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" --lib="$rux" "$here/cclint.rux" "$scratch/cclint" || { echo "FAIL build cclint"; exit 2; }
timeout 900 "$root/rux/build/ruxc" "$rux/ccdiag/ccdiag.rux" "$scratch/ccdiag" || { echo "FAIL build ccdiag"; exit 2; }
RUL_LANG="$root" sh "$here/pp/build.sh" "$scratch/ccpp" || { echo "FAIL build ccpp"; exit 2; }
predef=
if [ -n "$FTLC" ]; then
  : > "$scratch/empty.c"
  # _Noreturn stays a keyword: cclint reads it, but not the attribute FTLC defines it as
  "$FTLC" -E -dM "$scratch/empty.c" | grep -v '^#define _Noreturn ' > "$scratch/predef.c" && predef="--predef $scratch/predef.c"
fi
# the scenario of the file $1, in its directory
scenario() {
  # a quoted include is a file of the program: ccpp reads it
  if grep -E '^[[:space:]]*#' "$1" | grep -qvE '^[[:space:]]*#[[:space:]]*include[[:space:]]*<'; then
    # shellcheck disable=SC2086
    timeout 30 "$scratch/ccpp" $predef "$1" > "$scratch/records" || return 3
    cat "$scratch/records" "$1" | timeout 30 "$scratch/cclint" "$1"
  else
    timeout 30 "$scratch/cclint" "$1" < "$1"
  fi
}
flags='unused-variable|unused-parameter|return-type|parentheses|self-assign|redundant-expr|duplicated-cond|duplicated-branches|unreachable-code|implicit-fallthrough|sign-compare|type-limits|shift-count-overflow|shift-count-negative|array-compare|infinite-recursion|switch|return-local-addr|sizeof-pointer|uninitialized|format|array-bounds|int-division|discarded-qualifiers|read-only-assignment|padding|unused-result|deprecated-declarations'
# the diagnostic blocks of the flags above, one blank line after each
keep() {
  awk -v re="\\\\[-W($flags)\\\\]\$" '
    /^[^ ].*: warning: / { on = ($0 ~ re); paren = ($0 ~ /-Wparentheses]$/); if (on) { if (n++) print ""; print } next }
    /^$/ { on = 0; next }
    on { print; if (paren && $0 ~ /^ *help: /) on = 0 }'
}
files="$*"
[ -n "$files" ] || files=$(ls "$here"/tests/*.c)
pass=0; fail=0
for src in $files; do
  name=$(basename "$src" .c)
  dir=$(dirname "$src")
  (cd "$dir" && scenario "$name.c" > "$scratch/$name.scn" 2>"$scratch/err")
  got=$?
  if [ $got -ne 0 ]; then fail=$((fail + 1)); echo "FAIL $name (status $got) $(cat "$scratch/err")"; continue; fi
  { echo "file $name.c"; cat "$scratch/$name.scn"; } | "$scratch/ccdiag" | keep > "$scratch/$name.ours"
  if [ -n "$FTLC" ]; then
    (cd "$dir" && "$FTLC" --all-warnings -Wall -Wextra -c "$name.c" -o "$scratch/$name.o" 2>&1) | keep > "$scratch/$name.ref"
    grep ': warning: ' "$scratch/$name.ref" > "$scratch/$name.refh"
    grep ': warning: ' "$scratch/$name.ours" > "$scratch/$name.oursh"
    if ! cmp -s "$scratch/$name.refh" "$scratch/$name.oursh"; then
      fail=$((fail + 1)); echo "FAIL $name (warnings)"; diff "$scratch/$name.refh" "$scratch/$name.oursh"
    elif ! cmp -s "$scratch/$name.ref" "$scratch/$name.ours"; then
      fail=$((fail + 1)); echo "FAIL $name (rendering)"; diff "$scratch/$name.ref" "$scratch/$name.ours"
    else
      pass=$((pass + 1)); echo "ok $name: $(grep -c ': warning: ' "$scratch/$name.ref") warnings"
    fi
    [ -n "$WRITE" ] && cp "$scratch/$name.ours" "$dir/$name.expected"
  elif cmp -s "$scratch/$name.ours" "$dir/$name.expected"; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1)); echo "FAIL $name"; diff "$dir/$name.expected" "$scratch/$name.ours"
  fi
done
echo "cclint: $pass same, $fail different"
[ "$fail" -eq 0 ]
