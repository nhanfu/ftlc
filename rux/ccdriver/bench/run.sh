#!/bin/sh
# run.sh: build every bench/*.c with the Rux driver at -O0 and -O1 and with
# FTLC at -O2, then print the average wall time (ms) of each binary.
set -u

ROOT=$(cd "$(dirname "$0")/../../.." && pwd) || exit 1
cd "$ROOT" || exit 1

RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
export RUL_LANG TMPDIR

FTLC=${FTLC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2}
DRIVER=rux/ccdriver/ftlc-rux.sh
ROUNDS=${BENCH_ROUNDS:-5}
OUT=${BENCH_BUILD:-$TMPDIR/ccdriver-bench}
mkdir -p "$OUT" || exit 1

now_ns() {
  date +%s%N
}

time_bin() {
  bin=$1
  total=0
  i=0
  while [ "$i" -lt "$ROUNDS" ]; do
    t0=$(now_ns)
    "$bin" >/dev/null 2>&1
    rc=$?
    if [ "$rc" -ne 0 ]; then
      echo "bench: $bin exited $rc" >&2
      exit 1
    fi
    t1=$(now_ns)
    total=$((total + t1 - t0))
    i=$((i + 1))
  done
  awk -v ns="$total" -v n="$ROUNDS" 'BEGIN { printf "%.2f", ns / n / 1000000 }'
}

echo "program	-O0 ms	-O1 ms	FTLC -O2 ms"
sum0=0
sum1=0
sumf=0
count=0
for src in rux/ccdriver/bench/*.c; do
  [ -e "$src" ] || continue
  name=$(basename "$src" .c)
  sh "$DRIVER" "$src" -o "$OUT/$name.O0" -O0 >/dev/null 2>&1 || {
    echo "bench: Rux -O0 build failed for $name" >&2
    exit 1
  }
  sh "$DRIVER" "$src" -o "$OUT/$name.O1" -O1 >/dev/null 2>&1 || {
    echo "bench: Rux -O1 build failed for $name" >&2
    exit 1
  }
  FTLC_NOCACHE=1 "$FTLC" -o "$OUT/$name.ftlc" "$src" -O2 >/dev/null 2>&1 || {
    echo "bench: FTLC -O2 build failed for $name" >&2
    exit 1
  }
  m0=$(time_bin "$OUT/$name.O0")
  m1=$(time_bin "$OUT/$name.O1")
  mf=$(time_bin "$OUT/$name.ftlc")
  echo "$name	$m0	$m1	$mf"
  sum0=$(awk -v a="$sum0" -v b="$m0" 'BEGIN { printf "%.2f", a + b }')
  sum1=$(awk -v a="$sum1" -v b="$m1" 'BEGIN { printf "%.2f", a + b }')
  sumf=$(awk -v a="$sumf" -v b="$mf" 'BEGIN { printf "%.2f", a + b }')
  count=$((count + 1))
done
if [ "$count" -gt 0 ]; then
  echo "total	$sum0	$sum1	$sumf"
fi
