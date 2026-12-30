#!/bin/sh
# Builds the reference harness (ref/harness.cpp) against an FTLC source tree, as ref/dump.cpp is built in cclex/ref.
# usage: build.sh FTLC_SRC_TREE OUT_BINARY
set -e
src="$1"; out="$2"
here=$(cd "$(dirname "$0")" && pwd)
g++ -std=c++23 -O1 -w -DFTL_ARCH_X64 -DFTL_OS_LINUX -I"$src/src" -I"$src/build/gen" \
    -I"$src/src/front" -I"$src/src/support" -I"$src/src" -iquote "$src/src" \
    "$here/harness.cpp" -static -o "$out"
