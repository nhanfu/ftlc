#!/bin/sh
# verify.sh: builds every repro.c with the reference and with ftlc-rux.sh (-O0 -O1 -O2) and prints the results
: "${FTLC_REF:=/home/claude/r428/build/stage2}" "${FTLC_RUX:=/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh}"
export RUL_LANG=${RUL_LANG:-/home/claude/nhanfu/rul-lang} FTLC_NOCACHE=1
here=$(cd "$(dirname "$0")" && pwd); t=$(mktemp -d)
for f in "$here"/[0-9]*/repro.c "$here"/refusals/*.c; do
  "$FTLC_REF" -w -O1 -o $t/r "$f" -lm; w="$($t/r 2>&1; echo "rc=$?")"; echo "$f"; echo "  ref: $w" | tr '\n' ' '; echo
  for o in 0 1 2; do rm -f $t/x; sh "$FTLC_RUX" -O$o -o $t/x "$f" >$t/log 2>&1; c=$?
    if [ $c = 0 ]; then g="$($t/x 2>&1; echo "rc=$?")"; else g="refused, driver status $c"; fi
    [ "$g" = "$w" ] && s=same || s=WRONG; echo "  O$o $s: $g" | tr '\n' ' '; echo; done
done
rm -rf $t
