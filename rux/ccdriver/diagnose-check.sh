#!/bin/sh
# Compile each program of diagnose-tests, which must fail, and compare its first message with NAME.err.
# RUL_LANG must name a built rul-lang checkout.
cd "$(dirname "$0")/diagnose-tests" || exit 2
pass=0
fail=0
for src in *.c; do
  want=${src%.c}.err
  got=$(sh ../ftlc-rux.sh "$src" -o /dev/null 2>&1 | grep -E "^$src:|error:" | head -1)
  if [ "$got" = "$(cat "$want")" ]; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1))
    echo "FAIL $src: $got"
  fi
done
echo "diagnose: $pass passed, $fail failed"
[ $fail = 0 ]
