#!/bin/sh
# Builds the reference DWARF writer (dwarf_ref.cpp) from an FTLC source tree, which is only read.
# usage: build.sh FTLC_SRC_TREE OUT_BINARY      (CXX: the C++23 compiler, g++-14 by default)
# The list of includes of FTLC's unity.cpp is written next to OUT_BINARY with one change: around os/dwarf.cpp the name
# dwarf_sections is dwarf_sections_real, so that the harness can take the calls of the ELF writer.
set -e
src="$1"; out="$2"
here=$(cd "$(dirname "$0")" && pwd)
gen="$out.gen"
mkdir -p "$gen"
awk '/^#include "os\/dwarf.cpp"/ {
       print "#define dwarf_sections dwarf_sections_real"; print; print "#undef dwarf_sections"; next }
     { print }' "$src/src/unity.cpp" > "$gen/unity_dump.inc"
"${CXX:-g++-14}" -std=c++23 -O1 -w -DFTL_ARCH_X64 -DFTL_OS_LINUX -I"$gen" -I"$src/src" -I"$src/build/gen" \
    -I"$src/src/front" -I"$src/src/support" -iquote "$src/src" "$here/dwarf_ref.cpp" -static -o "$out"
rm -rf "$gen"
