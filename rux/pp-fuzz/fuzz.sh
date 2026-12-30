#!/bin/sh
# fuzz.sh FTLC PP SEED COUNT OUTDIR [valid]: generate COUNT random inputs with gen.py (seed SEED; `valid` as gen.py), compare them with check.sh,
# and shrink every DIFF with minimise.py into OUTDIR/min/. Two shrink jobs run at a time.
# Output: OUTDIR/check.out (the check.sh log), OUTDIR/min/NAME.KIND (minimised inputs), OUTDIR/min/NAME.KIND.log.
[ $# = 5 ] || [ $# = 6 ] || { echo "usage: fuzz.sh FTLC PP SEED COUNT OUTDIR [valid]" >&2; exit 2; }
D=$(cd "$(dirname "$0")" && pwd)
F=$(realpath "$1") && P=$(realpath "$2") || exit 2
seed=$3
count=$4
out=$(realpath -m "$5")
rm -rf "$out"
mkdir -p "$out/min" || exit 2
python3 "$D/gen.py" "$out/in" "$count" "$seed" $6 || exit 2
cp -r "$D/hand/inc" "$out/in/" || exit 2
(cd "$out/in" && "$D/check.sh" "$F" "$P" g*.c g*.cpp) > "$out/check.out" 2>&1
tail -1 "$out/check.out"
grep '^DIFF' "$out/check.out" | while read -r _ name kind rest; do
  echo "$name $kind"
done > "$out/diffs.txt"
xargs -P 2 -L 1 sh -c 'python3 "$0/minimise.py" "$0/check.sh" "$1" "$2" "$3/in/$4" "$5" "$3/min/$4.$5" > "$3/min/$4.$5.log" 2>&1' "$D" "$F" "$P" "$out" < "$out/diffs.txt"
echo "minimised: $(ls "$out/min" | grep -c -v log) inputs in $out/min"
