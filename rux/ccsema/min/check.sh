#!/bin/sh
# rux/ccsema/min/check.sh: Task 1 check. The lowering-only reference (rux/ccir-ref/lower-ref) is the truth.
#
# corpus/*.c: min's output must equal lower-ref's output, byte for byte, and min must exit 0.
# corpus/later/*.c: lower-ref prints IR for these, but they need the features of later tasks (division, a global
#   variable, a second function), so min must exit 3 and print nothing.
#
# usage: check.sh [LOWER_REF_BINARY]   (or set LOWER_REF; RUXC is the ruxc to build with; TMPDIR is a private directory)
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/../.." && pwd)
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
ref=${LOWER_REF:-${1:-/home/nhanjs/projects/ftlc-oc/_run/lower-ref}}
scratch=${TMPDIR:-/tmp}/ccsema-min-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
[ -x "$ref" ] || { echo "FAIL no executable: $ref"; exit 2; }

timeout 900 "$ruxc" --lib="$rux" "$here/min.rux" "$scratch/min" > "$scratch/build.log" 2>&1 || { echo "FAIL build min.rux"; cat "$scratch/build.log"; exit 2; }

same=0; bad=0; later=0
for src in "$here"/corpus/*.c; do
  name=$(basename "$src")
  timeout 60 "$ref" "$src" > "$scratch/want" 2> "$scratch/err"
  [ $? -eq 0 ] || { bad=$((bad + 1)); echo "FAIL lower-ref status on $name"; continue; }
  timeout 60 "$scratch/min" < "$src" > "$scratch/got" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -ne 0 ]; then bad=$((bad + 1)); echo "FAIL min status $rc on $name"; continue; fi
  if cmp -s "$scratch/got" "$scratch/want"; then same=$((same + 1)); else bad=$((bad + 1)); echo "FAIL differs from lower-ref: $name"; fi
done
for src in "$here"/corpus/later/*.c; do
  name=$(basename "$src")
  timeout 60 "$scratch/min" < "$src" > "$scratch/got" 2> "$scratch/err"
  rc=$?
  if [ "$rc" -eq 3 ] && [ ! -s "$scratch/got" ]; then later=$((later + 1)); else bad=$((bad + 1)); echo "FAIL $name should be status 3 with no output (status $rc)"; fi
done

# a file that is not a function of the form above is refused too
printf 'int main(void) { return 1 +; }\n' > "$scratch/syntax.c"
timeout 60 "$scratch/min" < "$scratch/syntax.c" > "$scratch/got" 2> "$scratch/err"
if [ $? -eq 3 ] && [ ! -s "$scratch/got" ]; then later=$((later + 1)); else bad=$((bad + 1)); echo "FAIL syntax error not refused"; fi

echo "ccsema min (Task 1): $same same as lower-ref, $later refused with status 3, $bad failed"
[ "$bad" -eq 0 ]
