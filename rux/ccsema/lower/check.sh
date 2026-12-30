#!/bin/sh
# rux/ccsema/lower/check.sh: builds the lowering program (lower.rux) and runs the corpus folders through it, with
# rux/ccsema/corpus/run.sh (stdin mode). Prints one run.sh summary line per folder: same (equal to lower-ref after
# renumbering), different, unsupported (status 3: a construct a later task lowers).
#
# The adapter's CCAST_* flags are 1: rux/ccast keeps a callee's name, a bare declaration's name and the step of ++ and --
# (lower/README.md lists them). Constructs the lowering does not cover are refused (status 3) and counted as unsupported.
#
# usage: check.sh [FOLDER...]     (default: task2_integers task3_operators task4_locals task5_control task6_pointers task7_structs task8_globals task9_functions task10_enum_typedef task11_floats task_init task_more)
# environment: RUXC (ruxc to build with), TMPDIR (a private directory)
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/../.." && pwd)
corpus="$rux/ccsema/corpus"
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc}
scratch=${TMPDIR:-/tmp}/ccsema-lower-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$ruxc" --lib="$rux" "$here/lower.rux" "$scratch/lower" > "$scratch/build.log" 2>&1 || { echo "FAIL build lower.rux"; cat "$scratch/build.log"; exit 2; }
[ $# -gt 0 ] || set -- task2_integers task3_operators task4_locals task5_control task6_pointers task7_structs task8_globals task9_functions task10_enum_typedef task11_floats task_init task_more task_headers
status=0
for folder in "$@"; do
  printf '%s: ' "$folder"
  MODE=stdin sh "$corpus/run.sh" "$scratch/lower" "$corpus/$folder"/*.c > "$scratch/summary" 2>&1
  rc=$?
  tail -1 "$scratch/summary"
  [ "$rc" -eq 0 ] || [ "$rc" -eq 3 ] || status=1
done
exit $status
