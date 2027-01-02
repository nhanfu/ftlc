#!/bin/sh
# abi-check.sh: structs by value across the System V ABI. rux/ccdriver/abi/{main,lib}.c are each built by ftlc-rux.sh
# and by gcc, linked in every mix, and each program must print what the all-gcc one prints.
#
#   RUL_LANG=<rul-lang> sh rux/ccdriver/abi-check.sh
#
# The port writes assembly (-S) and gcc assembles and links it, so gcc is needed.
ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 2
: "${RUL_LANG:?set RUL_LANG to the Rux checkout, built with bash rux/bootstrap.sh}"
W=$(mktemp -d "${TMPDIR:-/tmp}/abi-check.XXXXXX") || exit 2
trap 'rm -rf "$W"' EXIT
D=$ROOT/rux/ccdriver/abi
gcc -w -O1 -c "$D/lib.c" -o "$W/lib_gcc.o" && gcc -w -O1 -c "$D/main.c" -o "$W/main_gcc.o" || exit 2
gcc "$W/main_gcc.o" "$W/lib_gcc.o" -o "$W/ref" && "$W/ref" > "$W/want" || exit 2
passed=0
failed=0
for opt in -O0 -O2; do
  for src in lib main; do
    FTLC_RUX_STRICT=1 sh "$ROOT/rux/ccdriver/ftlc-rux.sh" "$D/$src.c" -S -o "$W/$src.s" $opt > "$W/log" 2>&1 &&
      gcc -c "$W/$src.s" -o "$W/${src}_rux.o" || { echo "FAIL $src$opt: build"; tail -3 "$W/log"; exit 1; }
  done
  for pair in rux:rux rux:gcc gcc:rux; do
    m=${pair%:*}
    l=${pair#*:}
    if gcc -Wl,-z,noexecstack "$W/main_$m.o" "$W/lib_$l.o" -o "$W/t" && timeout 10 "$W/t" > "$W/got" && cmp -s "$W/got" "$W/want"; then
      passed=$((passed + 1))
    else
      failed=$((failed + 1))
      echo "FAIL $opt main=$m lib=$l"
    fi
  done
done
echo "abi: $passed passed, $failed failed"
[ "$failed" -eq 0 ]
