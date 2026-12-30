#!/bin/sh
# Makes the input and the expected listing of one case: tests/cases/NAME.cpp is compiled by FTLC, the input NAME.in
# (see ../README.md) is written from the executable, and NAME.expected is the listing of the reference (ref/listing.cpp).
# The executable is built with -g (a symbol table, which the -S option of FTLC adds itself). The last line checks that the
# reference listing is FTLC's own -S listing of the same file (the header is FTLC's first line).
# usage: mkcase.sh FTLC_BINARY REF_LISTING NAME      (NAME is a case in tests/cases, without .cpp)
# FTLC_NOCACHE=1 is set for the compiler, as the reference is FTLC without its cache.
set -e
ftlc="$1"; ref="$2"; name="$3"
here=$(cd "$(dirname "$0")" && pwd)
cases="$here/cases"
scratch=${TMPDIR:-/tmp}/cclisting-case.$$
mkdir -p "$scratch"
trap 'rm -rf "$scratch"' EXIT
cd "$cases"
FTLC_NOCACHE=1 "$ftlc" -O0 -S "$name.cpp" -o "$scratch/$name.s"
FTLC_NOCACHE=1 "$ftlc" -O0 -g -o "$scratch/$name" "$name.cpp"
header=$(head -n 1 "$scratch/$name.s")
sh "$here/mkinput.sh" "$scratch/$name" "$name.names" "$header" > "$name.in"
"$ref" "$name.in" > "$name.expected"
cmp "$name.expected" "$scratch/$name.s" && echo "$name: the reference listing is FTLC's -S listing"
