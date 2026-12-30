#!/bin/sh
# Writes the expected tree of one C expression, from FTLC's own parser (ref/dump.cpp, built by build.sh).
# usage: gen.sh DUMP EXPR_FILE > EXPECTED
# EXPR_FILE holds the expression on its first line. It is wrapped in `return EXPR;` of int f(int a, int b, int c, int d),
# the identifiers are those parameters; g(int, int) and h(void) are declared for calls. The tree is the part of the dump under `Return`, dedented by six spaces.
# Scratch files go to $TMPDIR (set it to a private directory).
set -e
dump="$1"; file="$2"
scratch=${TMPDIR:-/tmp}/gen-expr.$$
mkdir -p "$scratch"
trap 'rm -rf "$scratch"' EXIT
e=$(head -n 1 "$file")
printf 'int g(int x, int y);\nint h(void);\nint main(void) { return 0; }\nint f(int a, int b, int c, int d) { return %s; }\n' "$e" > "$scratch/w.c"
"$dump" "$scratch/w.c" | awk '/^func f$/ { f = 1; next } f && /^    Return$/ { r = 1; next } r { sub(/^      /, ""); print }'
