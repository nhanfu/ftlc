#!/bin/sh
# Check the corpus: every expected/*.expected must be the output of the reference AST dump (ref/dump.cpp,
# FTLC's own parser), and, if a parser program is given, that parser must match every expected file.
#
# usage: check.sh [PARSER]
#   REF=path/to/refdump   use a built reference (see ref/build.sh)
#   FTLC_SRC=path/to/ftlc build the reference from that read-only FTLC source tree
#   If neither is set, the FTLC 0.4.28 source tree is taken from FTLC_SRC if it exists, else from the
#   task's reference path /tmp/claude-1000/s/215139395683/scratchpad/ftlc-base.
#
# Exit status: 0 ok, 1 difference, 2 usage/build problem, 3 only unsupported files from PARSER.
here=$(cd "$(dirname "$0")" && pwd)
scratch=${TMPDIR:-/tmp}/ccparse-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
parser=$1

if [ -z "$REF" ]; then
  src=${FTLC_SRC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base}
  [ -f "$src/src/unity.cpp" ] || {
    echo "check.sh: set REF to a built reference or FTLC_SRC to an FTLC source tree" >&2
    exit 2
  }
  REF="$scratch/refdump"
  sh "$here/ref/build.sh" "$src" "$REF" || { echo "FAIL build reference"; exit 2; }
fi

same=0; differ=0
for src in "$here"/corpus/*.c; do
  name=$(basename "$src" .c)
  exp="$here/expected/$name.expected"
  if [ ! -f "$exp" ]; then
    differ=$((differ + 1)); echo "MISSING $exp"; continue
  fi
  if timeout 30 "$REF" "$src" > "$scratch/ref" 2> "$scratch/err" && cmp -s "$scratch/ref" "$exp"; then
    same=$((same + 1))
  else
    differ=$((differ + 1)); echo "REFERENCE DIFFERS $src"
    head -4 "$scratch/err"
  fi
done
echo "reference: $same same, $differ different"
[ "$differ" -eq 0 ] || exit 1

if [ -n "$parser" ]; then
  MODE=${MODE:-auto} sh "$here/run.sh" "$parser" || exit $?
fi
exit 0
