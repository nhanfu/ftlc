#!/bin/sh
# Makes the test cases tests/cases/real_*.in from real compiles, with the reference built by build.sh.
# usage: mkreal.sh REF_BINARY
# Each program of ref/real is compiled with -g by the FTLC driver in REF_BINARY; the .in file has the inputs that
# dwarf_sections got and the .expected file has what it returned in that compile. The reference must give the same
# sections again from the text, or the case is not written.
set -e
ref=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
here=$(cd "$(dirname "$0")" && pwd)
scratch=${TMPDIR:-/tmp}/ccdwarf-mkreal.$$
mkdir -p "$scratch"
trap 'rm -rf "$scratch"' EXIT
one() {   # NAME SOURCE [FTLC OPTIONS]
  name=$1; source=$2; shift 2
  cp "$here/real/$source" "$scratch/"
  (cd "$scratch" && "$ref" --dump dump real -g "$@" "$source" -o prog)
  # the directory of the compile is private to this run
  sed "s|^cwd	.*|cwd	/work/real|" "$scratch/dump" > "$scratch/dump2"
  "$ref" "$scratch/dump" "$scratch/again"
  cmp "$scratch/again" "$scratch/real"
  "$ref" "$scratch/dump2" "$scratch/expected"
  cp "$scratch/dump2" "$here/../tests/cases/$name.in"
  cp "$scratch/expected" "$here/../tests/cases/$name.expected"
}
one real_plain_O0 plain.c -O0
one real_plain_O2 plain.c -O2
one real_records_O0 records.cpp -O0
one real_library_O0 library.cpp -O0
one real_library_O2 library.cpp -O2
ls -l "$here"/../tests/cases/real_*
