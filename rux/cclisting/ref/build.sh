#!/bin/sh
# Builds the reference listing from an FTLC source tree (the read-only copy of FTLC), as rux/cclex/ref/build.sh does.
# usage: build.sh FTLC_SRC_TREE OUT_BINARY
set -e
src="$1"; out="$2"
here=$(cd "$(dirname "$0")" && pwd)
g++ -std=c++23 -O1 -w -DFTL_ARCH_X64 -DFTL_OS_LINUX -I"$src/src" -I"$src/build/gen" \
    -I"$src/src/front" -I"$src/src/support" -I"$src/src" -iquote "$src/src" \
    "$here/listing.cpp" -static -o "$out"
