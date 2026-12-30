#!/bin/sh
# Tests of ccvscode.rux against FTLC's own emitter (ftlc --emit-vscode=DIR, src/driver/vscode.cpp).
# usage: RUL_LANG=path/to/rul-lang FTLC=path/to/ftlc sh check.sh   (FTLC_BIN is used when FTLC is not set)
# RUL_LANG is the Rux checkout (built with its rux/build/ruxc). Scratch files go to $TMPDIR (set it to a private directory).
# FTLC is run with FTLC_NOCACHE=1 inside a temporary directory; its output directory is the reference.
# Compared: tests/ok/*.txt. Each case is one letter (see ccvscode.rux); the output of the case must equal the file of FTLC
# with the same name (the cases D B 2 3 4 E are the files ftlc-holes-dollar, -brace, -fence2, -fence3, -fence4 and
# ftlc-escapes-brace; all.txt is the six of them in that order). Every output must match byte for byte.
# tests/status/N/*.txt: ccvscode must exit with status N and print nothing (the cases L and P are not supported: status 3).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
ftlc=${FTLC:-$FTLC_BIN}
: "${ftlc:?set FTLC to an FTLC binary (its --emit-vscode writes the reference)}"
scratch=$(mktemp -d "${TMPDIR:-/tmp}/ccvscode-check.XXXXXX") || exit 1
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$here/ccvscode.rux" "$scratch/ccvscode" || { echo "FAIL build"; exit 1; }
# the reference: FTLC's files of the syntax directory
mkdir "$scratch/ref" || exit 1
(cd "$scratch/ref" && FTLC_NOCACHE=1 timeout 300 "$ftlc" --emit-vscode="$scratch/ref/vs") || { echo "FAIL reference"; exit 1; }
syn="$scratch/ref/vs/syntaxes"
same=0; diff=0
check_ok() {   # check_ok NAME INPUT EXPECTED_FILE
  timeout 60 "$scratch/ccvscode" < "$2" > "$scratch/out" 2>"$scratch/err"; st=$?
  if [ "$st" -eq 0 ] && cmp -s "$scratch/out" "$3"; then
    same=$((same + 1))
  else
    diff=$((diff + 1)); echo "DIFFERENT $1 (status $st)"; head -3 "$scratch/err"
  fi
}
for f in "$here"/tests/ok/*.txt; do
  [ -f "$f" ] || continue
  name=$(basename "$f" .txt)
  case "$name" in
    dollar) want="$syn/ftlc-holes-dollar.tmLanguage.json" ;;
    brace) want="$syn/ftlc-holes-brace.tmLanguage.json" ;;
    fence2) want="$syn/ftlc-holes-fence2.tmLanguage.json" ;;
    fence3) want="$syn/ftlc-holes-fence3.tmLanguage.json" ;;
    fence4) want="$syn/ftlc-holes-fence4.tmLanguage.json" ;;
    escapes) want="$syn/ftlc-escapes-brace.tmLanguage.json" ;;
    all)
      want="$scratch/all.expected"
      cat "$syn/ftlc-holes-dollar.tmLanguage.json" "$syn/ftlc-holes-brace.tmLanguage.json" \
        "$syn/ftlc-holes-fence2.tmLanguage.json" "$syn/ftlc-holes-fence3.tmLanguage.json" \
        "$syn/ftlc-holes-fence4.tmLanguage.json" "$syn/ftlc-escapes-brace.tmLanguage.json" > "$want" ;;
    *) echo "FAIL no reference for $f"; exit 1 ;;
  esac
  check_ok "$f" "$f" "$want"
done
for d in "$here"/tests/status/*/; do
  want_st=$(basename "$d")
  for f in "$d"*.txt; do
    [ -f "$f" ] || continue
    timeout 60 "$scratch/ccvscode" < "$f" > "$scratch/out" 2>/dev/null; st=$?
    if [ "$st" -eq "$want_st" ] && [ ! -s "$scratch/out" ]; then
      same=$((same + 1))
    else
      diff=$((diff + 1)); echo "STATUS $f: ccvscode $st, want $want_st"
    fi
  done
done
echo "ccvscode: $same same, $diff different"
[ "$diff" -eq 0 ]
