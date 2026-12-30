#!/bin/sh
# Builds the reference diagnostic renderer from an FTLC source tree (the read-only copy of FTLC).
# usage: build.sh FTLC_SRC_TREE OUT_BINARY
# harness.cpp includes support/support.cpp (which includes diag_render.cpp unchanged and the rest of support)
# and calls FTLC's own render_text.
set -e
src="$1"; out="$2"
here=$(cd "$(dirname "$0")" && pwd)
if command -v clang++-21 >/dev/null 2>&1; then cxx=clang++-21; else cxx=${CXX:-g++}; fi
"$cxx" -std=c++23 -O1 -w -DFTL_ARCH_X64 -DFTL_OS_LINUX -I"$src/src" -I"$src/build/gen" \
    -I"$src/src/front" -I"$src/src/support" -I"$src/src" -iquote "$src/src" \
    "$here/harness.cpp" -static -o "$out"
