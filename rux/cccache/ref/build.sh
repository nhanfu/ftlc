#!/bin/sh
# Builds the reference harness from an FTLC source tree (read only), unchanged.
# usage: build.sh FTLC_SRC_TREE OUT_BINARY      (CXX names the compiler, default g++-14)
set -e
src="$1"; out="$2"
here=$(cd "$(dirname "$0")" && pwd)
"${CXX:-g++-14}" -std=c++23 -O1 -w -DFTL_ARCH_X64 -DFTL_OS_LINUX -I"$src/src" -I"$src/build/gen" \
    -I"$src/src/front" -I"$src/src/support" -iquote "$src/src" \
    "$here/cache_ref.cpp" -static -o "$out"
