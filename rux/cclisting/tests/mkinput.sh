#!/bin/sh
# Writes an input of cclisting.rux (the format is in ../README.md) for an executable.
# usage: mkinput.sh EXE NAMES_FILE HEADER > INPUT
#   EXE         the linked executable (an ELF file, x86-64)
#   NAMES_FILE  one name per line: the functions that the listing shows, as FTLC names them
#   HEADER      the first line of the listing (FTLC's own header, without its newline)
# The objdump call is the one of FTLC's src/driver/asm_listing.cpp, so the lines of the dump are the same.
set -e
exe="$1"; names="$2"; header="$3"
printf 'asmlisting 1\n'
printf 'H %s\n' "$header"
while IFS= read -r n; do
  [ -n "$n" ] && printf 'N %s\n' "$n"
done < "$names"
printf 'E '
od -An -v -tx1 "$exe" | tr -d ' \n'
printf '\n'
# the dump line that names the file ("PATH:     file format ...") gets EXE for the name: the program ignores that line, and
# the input then holds no directory of the machine that made it
objdump -t -d -w --no-show-raw-insn -M att,suffix "$exe" | sed -e 's|^.*:     file format|EXE:     file format|' -e 's/^/D /'
