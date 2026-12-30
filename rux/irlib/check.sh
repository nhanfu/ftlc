#!/bin/sh
# rux/irlib/check.sh: irprint.rux (the module irlib.ir) reads the full IR format (IRREF_FULL=1 from irpass-ref) and prints the plain format.
# For every .c in rux/ccir/tests and rux/ccir-ref/tests, and for the passes lvn and eliminate_dead_code:
#   IRREF_FULL=1 irpass-ref PASS FILE.c --before | irprint   must equal   irpass-ref PASS FILE.c --before   byte for byte.
# The plain text is also read back by irprint unchanged (a second, smaller check per file).
# usage: check.sh [IRPASS_REF_BINARY]   (or set IRPASS_REF; RUXC is the ruxc to build with)
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
bin=${IRPASS_REF:-${1:-$here/../../../_run/irpass-ref}}
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/develop-merge/rux/build/ruxc}
scratch=${TMPDIR:-/tmp}/irprint-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
[ -x "$bin" ] || { echo "FAIL no executable: $bin"; exit 1; }
timeout 900 "$ruxc" --lib="$here/.." "$here/irprint.rux" "$scratch/irprint" > "$scratch/build.log" 2>&1 || { echo "FAIL build rux/irlib/irprint.rux"; cat "$scratch/build.log"; exit 1; }
same=0; diff=0; refbad=0; plain_same=0; plain_diff=0
for dir in "$here/../ccir/tests" "$here/../ccir-ref/tests" "$here/../ccfull/tests"; do
  for src in "$dir"/*.c; do
    [ -f "$src" ] || continue
    for p in lvn eliminate_dead_code; do
      name="$(basename "$(dirname "$dir")")/$(basename "$src") $p"
      if ! FTLC_NOCACHE=1 timeout 120 "$bin" "$p" "$src" --before > "$scratch/plain" 2>"$scratch/err"; then
        refbad=$((refbad + 1)); echo "REF FAIL $name"; continue
      fi
      if ! IRREF_FULL=1 FTLC_NOCACHE=1 timeout 120 "$bin" "$p" "$src" --before > "$scratch/full" 2>"$scratch/err"; then
        refbad=$((refbad + 1)); echo "REF FAIL (full) $name"; continue
      fi
      if ! grep -q '^; irref-full 1$' "$scratch/full"; then
        diff=$((diff + 1)); echo "FAIL no full header $name"; continue
      fi
      timeout 60 "$scratch/irprint" < "$scratch/full" > "$scratch/out" 2>"$scratch/err"
      rc=$?
      if [ "$rc" -eq 0 ] && cmp -s "$scratch/out" "$scratch/plain"; then
        same=$((same + 1))
      else
        diff=$((diff + 1)); echo "FAIL full $name (status $rc)"
      fi
      timeout 60 "$scratch/irprint" < "$scratch/plain" > "$scratch/out" 2>"$scratch/err"
      rc=$?
      if [ "$rc" -eq 0 ] && cmp -s "$scratch/out" "$scratch/plain"; then
        plain_same=$((plain_same + 1))
      else
        plain_diff=$((plain_diff + 1)); echo "FAIL plain $name (status $rc)"
      fi
    done
  done
done
echo "irprint: $same same, $diff different, $refbad reference failures (plain input: $plain_same same, $plain_diff different)"
[ "$diff" -eq 0 ] && [ "$refbad" -eq 0 ] && [ "$plain_diff" -eq 0 ]
