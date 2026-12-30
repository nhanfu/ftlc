#!/bin/sh
# Builds the reference formatter from an FTLC source tree (the read-only copy of FTLC).
# usage: build.sh FTLC_SRC_TREE OUT_BINARY
# It compiles ref/harness.cpp against src/support/format.h of that tree, which is used unchanged.
set -e
src="$1"; out="$2"
here=$(cd "$(dirname "$0")" && pwd)
g++ -std=c++23 -O1 -w -DFTL_ARCH_X64 -DFTL_OS_LINUX -I"$src/src" -I"$src/build/gen" \
    -I"$src/src/front" -I"$src/src/support" -I"$src/src" -iquote "$src/src" \
    "$here/harness.cpp" -static -o "$out"
# the compile-time rules of the brace checker (static_check.cpp): this fails if FTLC's rules have changed
g++ -std=c++23 -fsyntax-only -w -DFTL_ARCH_X64 -DFTL_OS_LINUX -I"$src/src" -I"$src/build/gen" \
    -I"$src/src/front" -I"$src/src/support" -I"$src/src" -iquote "$src/src" "$here/static_check.cpp"
