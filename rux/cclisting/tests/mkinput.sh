#!/bin/sh
# Writes an input of cclisting.rux (the format is in ../README.md) for an executable.
# usage: mkinput.sh EXE NAMES_FILE HEADER [CCLISTING] > INPUT
#   EXE         the linked executable (an ELF file, x86-64)
#   NAMES_FILE  one name per line: the functions that the listing shows, as FTLC names them
#   HEADER      the first line of the listing (FTLC's own header, without its newline)
#   CCLISTING   the built program. With it, the second dumps that the listing needs (the code after a jump table) are added:
#               the program names each one on stderr and ends with status 5 until the input has them all
# The objdump calls are the ones of FTLC's src/driver/asm_listing.cpp, so the lines of the dumps are the same.
set -e
exe="$1"; names="$2"; header="$3"; prog="$4"
tmp=$(mktemp -d "${TMPDIR:-/tmp}/cclisting-input.XXXXXX")
trap 'rm -rf "$tmp"' EXIT
# the dump line that names the file ("PATH:     file format ...") gets EXE for the name: the program ignores that line, and
# the input then holds no directory of the machine that made it
noname='s|^.*:     file format|EXE:     file format|'
{
  printf 'asmlisting 1\n'
  printf 'H %s\n' "$header"
  while IFS= read -r n; do
    [ -n "$n" ] && printf 'N %s\n' "$n"
  done < "$names"
  printf 'E '
  od -An -v -tx1 "$exe" | tr -d ' \n'
  printf '\n'
  objdump -t -d -w --no-show-raw-insn -M att,suffix "$exe" | sed -e "$noname" -e 's/^/D /'
} > "$tmp/in"
while [ -n "$prog" ]; do
  st=0
  "$prog" < "$tmp/in" > /dev/null 2> "$tmp/err" || st=$?
  [ "$st" -eq 5 ] || break
  read -r word start stop < "$tmp/err"
  [ "$word" = redump ] || exit 1
  printf 'R %s %s\n' "${start#0x}" "${stop#0x}" >> "$tmp/in"
  objdump "--start-address=$start" -d -w --no-show-raw-insn -M att,suffix "$exe" "--stop-address=$stop" \
    | sed -e "$noname" -e 's/^/T /' >> "$tmp/in"
done
cat "$tmp/in"
