#!/bin/sh
# Writes the expected trees of the statements of a function body, from FTLC's own parser (ref/dump.cpp, built by build.sh).
# usage: gen_stmt.sh DUMP STMT_FILE > EXPECTED
# STMT_FILE holds the statements; they are the body of int f(int a, int b, int c, int d), and g(int, int) and h(void)
# are declared for calls. The tree is the part of the dump under the body Block, dedented by four spaces.
# Scratch files go to $TMPDIR (set it to a private directory).
set -e
dump="$1"; file="$2"
scratch=${TMPDIR:-/tmp}/gen-stmt.$$
mkdir -p "$scratch"
trap 'rm -rf "$scratch"' EXIT
{
  printf 'int g(int x, int y);\nint h(void);\nint main(void) { return 0; }\nint f(int a, int b, int c, int d) {\n'
  cat "$file"
  printf '\n}\n'
} > "$scratch/w.c"
"$dump" "$scratch/w.c" | awk '/^func f$/ { f = 1; next } f && /^  Block$/ { r = 1; next } r { sub(/^    /, ""); print }'
