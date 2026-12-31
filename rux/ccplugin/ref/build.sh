#!/bin/sh
# Builds the reference of rux/ccplugin from an FTLC source tree (a read-only copy) with FTLC itself.
# usage: build.sh FTLC_SRC_TREE FTLC_BINARY OUT_BINARY
# harness.cpp includes FTLC's unity source unchanged, so the helpers it calls are FTLC's own code.
set -e
src="$1"; ftlc="$2"; out="$3"
here=$(cd "$(dirname "$0")" && pwd)
case $out in /*) ;; *) out=$PWD/$out ;; esac
cd "$src"
FTLC_NOCACHE=1 "$ftlc" -std=c++23 -O0 -w -DFTL_ARCH_X64 -DFTL_OS_LINUX -I. -Isrc -Isrc/front -Isrc/support \
    -Ibuild/gen -I"$here" "$here/harness.cpp" -o "$out"
