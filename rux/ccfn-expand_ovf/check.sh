#!/bin/sh
# The port reads the full format (IRREF_FULL=1); the plain text is not enough for the Ovf flags.
# usage: check.sh PORT_BINARY IRPASS_REF  - compares the port with the reference after-text for the sanitizer tests
# (the checked Ovf forms; cmp.sh does not pass -fsanitize). Prints one line per file and a count.
dir=$(cd "$(dirname "$0")" && pwd); port=$1; ref=$2; S=/home/nhanjs/projects/ftlc-oc/_run
T=$(mktemp -d "${TMPDIR:-/tmp}/ovfchk.XXXXXX") || exit 1; trap 'rm -rf "$T"' EXIT
same=0; diff=0; unsup=0
for f in "$dir"/tests/sanitize/*.c; do
  b=$(basename "$f" .c)
  FTLC_NOCACHE=1 timeout 120 "$ref" expand_ovf "$f" --before -fsanitize=signed-integer-overflow > "$T/b" 2>/dev/null || { diff=$((diff+1)); echo "SKIP $b"; continue; }
  IRREF_FULL=1 FTLC_NOCACHE=1 timeout 120 "$ref" expand_ovf "$f" --before -fsanitize=signed-integer-overflow > "$T/in" 2>/dev/null || { diff=$((diff+1)); echo "SKIP $b"; continue; }
  FTLC_NOCACHE=1 timeout 120 "$ref" expand_ovf "$f" --after -fsanitize=signed-integer-overflow > "$T/a" 2>/dev/null || { diff=$((diff+1)); echo "SKIP $b"; continue; }
  sed -i '/^===== /d' "$T/a" "$T/b" "$T/in"
  timeout 30 "$port" < "$T/in" > "$T/o" 2>/dev/null; rc=$?
  if [ $rc = 3 ]; then unsup=$((unsup+1)); echo "UNSUP $b"
  elif [ $rc = 0 ] && { cmp -s "$T/o" "$T/a" || [ "$(awk -f $S/renum.awk "$T/o")" = "$(awk -f $S/renum.awk "$T/a")" ]; }; then same=$((same+1)); echo "SAME $b"
  else diff=$((diff+1)); echo "DIFF rc=$rc $b"; fi
done
echo "sanitize: same=$same diff=$diff unsupported=$unsup"
[ "$diff" = 0 ] && [ "$unsup" = 0 ]
