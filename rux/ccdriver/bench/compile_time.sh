#!/bin/sh
# compile_time.sh: average wall time (ms) to build each large test project
# with the Rux driver and with the FTLC reference binary.
set -u

ROOT=$(cd "$(dirname "$0")/../../.." && pwd) || exit 1
cd "$ROOT" || exit 1

RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
export RUL_LANG TMPDIR

FTLC=${FTLC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2}
DRIVER=rux/ccdriver/ftlc-rux.sh
ROUNDS=${COMPILE_ROUNDS:-5}
OUT=${COMPILE_BENCH_BUILD:-$TMPDIR/ccdriver-compile-bench}
mkdir -p "$OUT" || exit 1

now_ns() {
  date +%s%N
}

time_build() {
  total=0
  i=0
  while [ "$i" -lt "$ROUNDS" ]; do
    t0=$(now_ns)
    "$@" >/dev/null 2>&1
    rc=$?
    if [ "$rc" -ne 0 ]; then
      echo "compile_time: build failed: $*" >&2
      exit 1
    fi
    t1=$(now_ns)
    total=$((total + t1 - t0))
    i=$((i + 1))
  done
  awk -v ns="$total" -v n="$ROUNDS" 'BEGIN { printf "%.1f", ns / n / 1000000 }'
}

echo "program	-O	Rux ms	FTLC ms	ratio"
for proj in interp ray lz chess; do
  for opt in -O0 -O1 -O2; do
    r=$(time_build sh "$DRIVER" "$opt" -o "$OUT/$proj.rux" rux/ccdriver/tests/$proj/*.c)
    f=$(FTLC_NOCACHE=1 time_build "$FTLC" "$opt" -o "$OUT/$proj.ftlc" rux/ccdriver/tests/$proj/*.c)
    ratio=$(awk -v a="$r" -v b="$f" 'BEGIN { printf "%.1f", a / b }')
    echo "$proj	$opt	$r	$f	${ratio}x"
  done
done
