#!/bin/sh
# Compare a port's lowering output with the lower-ref IR saved beside each corpus input.
#
# usage: run.sh PROGRAM [FILE.c...]
#   PROGRAM is run once per C file with the file's path as its argument (MODE=arg, the default),
#   or with the source on stdin (MODE=stdin). Its stdout is the port's IR text.
#   Without FILE arguments, every task*/NN_*.c under this folder is compared.
#   Expected output: the .ir beside each .c, made by lower-ref (rux/ccir-ref/lower-ref).
#   Both sides are passed through renum.awk first, so only the choice of %N numbers is ignored;
#   block numbers (bN) and everything else must match exactly.
#   TIMEOUT is the per-file timeout in seconds (default 30).
#
# Counts: same (equal after renumbering), different (program failed with status other than 3,
# or its output differs), unsupported (program exited with status 3; nothing is compared).
# Exit status: 0 no different file; 1 at least one different file; 2 usage or setup error;
#              3 only unsupported files (no different file, at least one unsupported).
here=$(cd "$(dirname "$0")" && pwd)
prog=$1
[ -n "$prog" ] || { echo "usage: run.sh PROGRAM [FILE.c...]" >&2; exit 2; }
shift
case "$prog" in /*) ;; *) prog=$(cd "$(dirname "$prog")" && pwd)/$(basename "$prog") ;; esac
[ -x "$prog" ] || { echo "run.sh: $prog is not executable" >&2; exit 2; }
scratch=${TMPDIR:-/tmp}/ccsema-corpus.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
mode=${MODE:-arg}
tmo=${TIMEOUT:-30}

if [ "$#" -eq 0 ]; then
  set -- "$here"/task*/*.c
fi

rux=$(cd "$here/../.." && pwd)
ruxc=${RUXC:-${RUL_LANG:+$RUL_LANG/rux/build/ruxc}}
[ -n "$ruxc" ] || ruxc=/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc
pp=${PP:-}
need_pp=0
for s in "$@"; do
  if [ -f "$s" ] && grep -q '^[[:space:]]*#include' "$s"; then need_pp=1; fi
done
if [ "$need_pp" -eq 1 ] && [ -z "$pp" ]; then
  pp="$scratch/pp"
  if ! timeout 900 "$ruxc" --lib="$rux" "$rux/pp/pp.rux" "$pp" > "$scratch/pp.build" 2>&1; then
    echo "run.sh: building pp failed" >&2; cat "$scratch/pp.build" >&2; exit 2
  fi
fi
pp_inc="$rux/ccast/inc"
pp_predef="$pp_inc/predef-c.txt"

same=0; diff=0; unsup=0
for src in "$@"; do
  exp="${src%.c}.ir"
  name=$(basename "$(dirname "$src")")/$(basename "$src")
  if [ ! -f "$exp" ]; then
    echo "DIFF $name: no expected file $exp"; diff=$((diff + 1)); continue
  fi
  inp="$src"
  if grep -q '^[[:space:]]*#include' "$src"; then
    inp="$scratch/pre.c"
    if ! timeout "$tmo" "$pp" --predef "$pp_predef" -I "$(dirname "$src")" -I "$pp_inc" -I /usr/include/x86_64-linux-gnu -I /usr/include "$src" 2> "$scratch/pperr" | sed '/^#/d' > "$inp"; then
      echo "DIFF $name: preprocess failed: $(head -c 120 "$scratch/pperr")"; diff=$((diff + 1)); continue
    fi
  fi
  out="$scratch/out"; err="$scratch/err"
  if [ "$mode" = stdin ]; then
    timeout "$tmo" "$prog" < "$inp" > "$out" 2> "$err"
  else
    timeout "$tmo" "$prog" "$inp" > "$out" 2> "$err"
  fi
  rc=$?
  if [ "$rc" -eq 3 ]; then
    unsup=$((unsup + 1)); echo "UNSUPPORTED $name"; continue
  fi
  if [ "$rc" -ne 0 ]; then
    diff=$((diff + 1)); echo "DIFF $name: status $rc"; continue
  fi
  awk -f "$here/renum.awk" "$out" > "$scratch/got"
  awk -f "$here/renum.awk" "$exp" > "$scratch/want"
  if cmp -s "$scratch/got" "$scratch/want"; then
    same=$((same + 1))
  else
    diff=$((diff + 1)); echo "DIFF $name"
  fi
done

echo "same=$same different=$diff unsupported=$unsup"
[ "$diff" -eq 0 ] || exit 1
[ "$unsup" -eq 0 ] || exit 3
exit 0
