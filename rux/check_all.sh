#!/bin/sh
# Runs the tests of every Rux program here, one after the other, and prints a pass/fail table.
# usage: RUL_LANG=/path/to/rul-lang FTLC_SRC=/path/to/ftlc-0.4.28-tree sh rux/check_all.sh
# FTLC_SRC must hold a built compiler at build/stage2. Logs go to $TMPDIR/check_all.
here=$(cd "$(dirname "$0")" && pwd)
: "${RUL_LANG:?set RUL_LANG to the Rux checkout, built with bash rux/bootstrap.sh}"
: "${FTLC_SRC:?set FTLC_SRC to the FTLC 0.4.28 source tree}"
export RUL_LANG FTLC_SRC
logs=${TMPDIR:-/tmp}/check_all
mkdir -p "$logs" || exit 1
bad=0

run() {
  name=$1
  shift
  if timeout 1800 "$@" >"$logs/$name.log" 2>&1; then r=ok; else r="FAIL ($?)"; bad=1; fi
  printf '%-10s %-9s %s\n' "$name" "$r" "$(tail -1 "$logs/$name.log" | cut -c1-120)"
}

pp() {
  "$RUL_LANG/rux/build/ruxc" --lib="$here/pp" "$here/pp/pp.rux" "$logs/pp.bin" &&
    sh "$here/pp/check.sh" "$FTLC_SRC/build/stage2" "$logs/pp.bin"
}

# a shell function cannot be run by timeout, so the preprocessor has its own line
if pp >"$logs/pp.log" 2>&1; then r=ok; else r=FAIL; bad=1; fi
printf '%-10s %-9s %s\n' pp "$r" "$(tail -1 "$logs/pp.log" | cut -c1-120)"
run cclex sh "$here/cclex/check.sh"
run ccparse sh "$here/ccparse/expr/check.sh"
run ccasm sh "$here/ccasm/tests/check.sh"
run ccir sh "$here/ccir/check.sh" "$FTLC_SRC/build/stage2"
run ccsemver sh "$here/ccsemver/check.sh"
run cchash sh "$here/cchash/check.sh" "$FTLC_SRC"
run ccformat sh "$here/ccformat/check.sh"
run ccstruct sh "$here/ccstruct/check.sh"
run ccmkimage env FTLC="$FTLC_SRC" sh "$here/ccmkimage/check.sh"
run ccdiag env FTLC="$FTLC_SRC" sh "$here/ccdiag/check.sh"
echo "logs: $logs"
exit $bad
