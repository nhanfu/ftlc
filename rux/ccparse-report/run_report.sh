#!/bin/sh
# Measures the Rux C parsers on rux/ccparse-corpus and prints one line per corpus file, then the totals.
#
# usage: run_report.sh EXPR_PARSER STMT_PARSER [CORPUS_DIR]
#   Reads only; writes scratch files to $TMPDIR (default /tmp). Changes no parser and no expected file.
#
# Three measures per file:
#   literal   run.sh with the whole .c file as input (what the corpus README asks for)
#   func      the number of "func" entries in the expected output (a file with more than main needs
#             function definitions, which neither parser has)
#   body      the single-line body of int main(void) fed to STMT (the statement parser's input), compared with the
#             Block under func main of the expected output, dedented by four spaces. The Else and Step lines are
#             dropped from the parser output before the comparison, because the corpus expected files do not
#             print them (FTLC's IR does keep the else branch; see REPORT.md).
here=$(cd "$(dirname "$0")" && pwd)
corpus=${3:-$here/../ccparse-corpus}
expr=$1; stmt=$2
[ -x "$expr" ] && [ -x "$stmt" ] || { echo "usage: run_report.sh EXPR_PARSER STMT_PARSER [CORPUS_DIR]" >&2; exit 2; }
scratch=${TMPDIR:-/tmp}/ccparse-report.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
tmo=${TIMEOUT:-30}

echo "literal:" >&2
sh "$corpus/run.sh" "$stmt" > "$scratch/literal.txt" 2>&1; st=$?
echo "  stmt on whole files: exit $st, $(tail -n 1 "$scratch/literal.txt")" >&2
sh "$corpus/run.sh" "$expr" > "$scratch/literal2.txt" 2>&1; st=$?
echo "  expr on whole files: exit $st, $(tail -n 1 "$scratch/literal2.txt")" >&2

printf 'file\tfuncs\tbody\tresult\n'
for src in "$corpus"/corpus/*.c; do
  name=$(basename "$src" .c)
  exp="$corpus/expected/$name.expected"
  nf=$(grep -c '^func ' "$exp")
  body=$(sed -n 's/^int main(void) { \(.*\) }$/\1/p' "$src")
  if [ "$nf" -gt 1 ]; then
    printf '%s\t%s\t-\tblocked-extra-functions\n' "$name" "$nf"; continue
  fi
  if [ -z "$body" ]; then
    printf '%s\t%s\t-\tblocked-main-not-one-line\n' "$name" "$nf"; continue
  fi
  printf '%s\n' "$body" > "$scratch/body.txt"
  timeout "$tmo" "$stmt" < "$scratch/body.txt" > "$scratch/out.txt" 2>/dev/null; st=$?
  if [ "$st" -eq 3 ] && [ ! -s "$scratch/out.txt" ]; then
    printf '%s\t%s\t%s\tunsupported\n' "$name" "$nf" "$body"; continue
  fi
  if [ "$st" -ne 0 ]; then
    printf '%s\t%s\t%s\tparser-failed-%s\n' "$name" "$nf" "$body" "$st"; continue
  fi
  awk '/^ *(Else|Step)$/{ind=match($0,/[^ ]/)-1; skip=1; next} skip && match($0,/[^ ]/)-1 > ind {next} {skip=0; print}' \
    "$scratch/out.txt" > "$scratch/strip.txt"
  awk '/^func main$/{f=1;next} /^func /{f=0} f&&/^  Block$/{r=1;next} r&&/^  [A-Za-z]/{r=0} r{sub(/^    /,""); print}' \
    "$exp" > "$scratch/ref.txt"
  if cmp -s "$scratch/out.txt" "$scratch/ref.txt"; then res=same
  elif cmp -s "$scratch/strip.txt" "$scratch/ref.txt"; then res=same-after-dropping-else-step
  else res=differs; fi
  printf '%s\t%s\t%s\t%s\n' "$name" "$nf" "$body" "$res"
done
