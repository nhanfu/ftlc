#!/bin/sh
# rux/ccsema/layout_check.sh: checks ccsema.layout against FTLC. For every rux/ccsema/ref/tests/*.c, the types section that
# the typed symbol dump (rux/ccsema/ref/dump.cpp, the binary SYMREF) prints is taken, its numbers (size, align, offset)
# are removed, and the layout tool (layout_tool.rux) lays it out again: its output must equal the section byte for byte.
# Then malformed inputs must give status 3 and print nothing.
#
# usage: layout_check.sh       (SYMREF: the dump binary; RUXC: the ruxc to build with; TMPDIR: a private scratch directory)
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/.." && pwd)
symref=${SYMREF:-/home/nhanjs/projects/ftlc-oc/_run/sym-ref}
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
scratch=${TMPDIR:-/tmp}/layout-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT

timeout 900 "$ruxc" --lib="$rux" "$here/layout_tool.rux" "$scratch/layout" > "$scratch/build.log" 2>&1 || { echo "FAIL build layout_tool.rux"; cat "$scratch/build.log"; exit 2; }

# the types section of the dump, without the header line
types_section() {
  awk '/^types$/ { t = 1; next } /^globals$/ { t = 0 } t' "$1"
}
# the same struct text with the numbers taken out: the layout tool's input
strip_numbers() {
  sed -E -e 's/^(struct|union) ([^ ]+) size [0-9]+ align [0-9]+ fields [0-9]+$/\1 \2/' \
         -e 's/^  field ([^ ]+) (.*) offset [0-9]+ bits ([0-9]+)$/  field \1 bits \3 \2/'
}

ok=0; bad=0; structs=0
for src in "$rux"/ccsema/ref/tests/*.c; do
  [ -f "$src" ] || continue
  name=$(basename "$src" .c)
  "$symref" "$src" > "$scratch/dump.txt" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 0 ]; then bad=$((bad + 1)); echo "FAIL dump status $rc on $name"; continue; fi
  types_section "$scratch/dump.txt" > "$scratch/want.txt"
  strip_numbers < "$scratch/want.txt" > "$scratch/in.txt"
  timeout 30 "$scratch/layout" < "$scratch/in.txt" > "$scratch/got.txt" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 0 ]; then bad=$((bad + 1)); echo "FAIL layout status $rc on $name"; continue; fi
  if ! cmp -s "$scratch/got.txt" "$scratch/want.txt"; then
    bad=$((bad + 1)); echo "FAIL layout differs from FTLC on $name"; diff "$scratch/want.txt" "$scratch/got.txt" | head -20; continue
  fi
  structs=$((structs + $(grep -c '^struct \|^union ' "$scratch/want.txt")))
  ok=$((ok + 1))
done

# malformed input: status 3 and no output
reject() {
  printf "$1" > "$scratch/bad.txt"
  timeout 30 "$scratch/layout" < "$scratch/bad.txt" > "$scratch/bad.out" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 3 ] || [ -s "$scratch/bad.out" ]; then
    bad=$((bad + 1)); echo "FAIL not rejected ($2): status $rc"
  else
    ok=$((ok + 1))
  fi
}
reject 'struct a\n  field x bits 0 struct a\n' 'a struct that contains itself'
reject 'struct a\n  field x bits 0 struct b\nstruct b\n  field y bits 0 struct a\n' 'two structs that contain each other'
reject 'struct a\n  field x bits 3 int\n' 'a bit-field'
reject 'struct a\n  field x bits 0 widget\n' 'an unknown type word'
reject 'junk\n' 'a line of no format'
reject '  field x bits 0 int\n' 'a member before any struct'

# a pointer to the struct itself is fine: 8 bytes, the struct is 8 bytes
printf 'struct a\n  field next bits 0 ptr(struct a)\n' > "$scratch/self.txt"
printf 'struct a size 8 align 8 fields 1\n  field next ptr(struct a) offset 0 bits 0\n' > "$scratch/self.want"
timeout 30 "$scratch/layout" < "$scratch/self.txt" > "$scratch/self.out" 2> "$scratch/err"
if [ $? -eq 0 ] && cmp -s "$scratch/self.out" "$scratch/self.want"; then ok=$((ok + 1)); else bad=$((bad + 1)); echo "FAIL self pointer"; fi

echo "layout: $ok passed ($structs struct entries compared with FTLC), $bad failed"
[ "$bad" -eq 0 ]
