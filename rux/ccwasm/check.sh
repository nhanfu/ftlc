#!/bin/sh
# Build ccwasm and verify the generated wasm modules by running them.
# node is the wasm runtime used here. The available FTLC stage2 binary is
# x64-only and cannot emit wasm, so no byte-for-byte reference is available.
set -u
ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
cd "$ROOT" || exit 1
RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
export RUL_LANG TMPDIR
WORK=$(mktemp -d "$TMPDIR/ccwasm-check.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT HUP INT TERM

timeout 900 "$RUL_LANG/rux/build/ruxc" --lib="$ROOT/rux" rux/ccwasm/ccwasm.rux "$WORK/ccwasm" || {
  echo "FAIL build"; exit 1;
}
if ! command -v node >/dev/null 2>&1; then
  echo "ccwasm: no wasm runtime (node) found; cannot execute modules"
  exit 2
fi
pass=0
fail=0
run_case() {
  name=$1
  ir=$2
  want=$3
  extra=${4-}
  extra2=${5-}
  if ! timeout 60 "$WORK/ccwasm" < "$ir" > "$WORK/$name.wasm"; then
    echo "FAIL $name (ccwasm failed)"
    fail=$((fail + 1))
    return
  fi
  if timeout 20 node "$ROOT/rux/ccwasm/tests/run.mjs" "$WORK/$name.wasm" "$want" "$extra" "$extra2"; then
    echo "ok   $name"
    pass=$((pass + 1))
  else
    echo "FAIL $name"
    fail=$((fail + 1))
  fi
}
run_case arith rux/ccwasm/tests/arith.ir 45
run_case control rux/ccwasm/tests/control.ir 95
run_case memory rux/ccwasm/tests/memory.ir 146 8454160 2a000000
run_case float rux/ccwasm/tests/float.ir 131
run_case float_plain rux/ccwasm/tests/float_plain.ir 15
run_case fnptr rux/ccwasm/tests/fnptr.ir 104
run_case bulk rux/ccwasm/tests/bulk.ir 74
run_case struct rux/ccwasm/tests/struct.ir 34
run_case literals rux/ccwasm/tests/literals.ir 6
run_case fnptr_lower rux/ccwasm/tests/fnptr_lower.ir 9
run_case volatile rux/ccwasm/tests/volatile.ir 15
run_case switch_span rux/ccwasm/tests/switch_span.ir 10
run_case global_zero_meta rux/ccwasm/tests/global_zero_meta.ir 42
run_case vector rux/ccwasm/tests/vector.ir 33
run_case setjmp rux/ccwasm/tests/setjmp.ir 42
# unsupported vector and setjmp forms are refused with exit 3 (control_ok.ir is the accepted form of the same shapes)
for f in rux/ccwasm/tests/vector_refuse/*.ir rux/ccwasm/tests/setjmp_refuse/*.ir; do
  name=$(basename "$f" .ir)
  if [ "$name" = control_ok ]; then
    if "$WORK/ccwasm" < "$f" > "$WORK/$name.wasm"; then
      echo "ok   vector_refuse/$name (accepted)"
      pass=$((pass + 1))
    else
      echo "FAIL vector_refuse/$name"
      fail=$((fail + 1))
    fi
    continue
  fi
  "$WORK/ccwasm" < "$f" > "$WORK/$name.wasm" 2>/dev/null
  status=$?
  if [ "$status" -eq 3 ]; then
    echo "ok   vector_refuse/$name (exit 3)"
    pass=$((pass + 1))
  else
    echo "FAIL vector_refuse/$name (exit $status, wanted 3)"
    fail=$((fail + 1))
  fi
done
# -o FILE and --wasm32
"$WORK/ccwasm" --wasm32 -o "$WORK/o.wasm" < rux/ccwasm/tests/arith.ir || {
  echo "FAIL args"; fail=$((fail + 1));
}
if timeout 20 node "$ROOT/rux/ccwasm/tests/run.mjs" "$WORK/o.wasm" 45; then
  echo "ok   args/wasm32"
  pass=$((pass + 1))
else
  echo "FAIL args/wasm32"
  fail=$((fail + 1))
fi
if sh rux/ccwasm/check_c.sh; then
  pass=$((pass + 1))
else
  fail=$((fail + 1))
fi
echo "ccwasm: $pass passed, $fail failed (runtime: node $(node --version))"
[ "$fail" -eq 0 ]
