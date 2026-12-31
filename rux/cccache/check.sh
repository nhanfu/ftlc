#!/bin/sh
# Tests of the Rux program cccache.rux against FTLC's build cache: its own functions (ref/cache_ref.cpp, which includes
# src/driver/cache.cpp unchanged) and the ftlc binary, on caches that ftlc makes.
# usage: FTLC=/path/to/ftlc-source check.sh
# FTLC is the FTLC source tree with a built build/stage2. RUL_LANG is the Rux checkout (rul-lang), built with
# bash rux/bootstrap.sh. Needs g++-14 (or CXX) and python3. Scratch files go to $TMPDIR.
D=$(cd "$(dirname "$0")" && pwd) || exit 2
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
ftlc=${FTLC:?set FTLC to the FTLC source tree (with build/stage2)}
[ -x "$ftlc/build/stage2" ] || { echo "no $ftlc/build/stage2" >&2; exit 2; }
scratch=${TMPDIR:-/tmp}/cccache-check.$$
mkdir -p "$scratch/t" || exit 2
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" "$D/cccache.rux" "$scratch/cccache" || { echo "FAIL build of cccache.rux"; exit 1; }
timeout 900 sh "$D/ref/build.sh" "$ftlc" "$scratch/cache_ref" || { echo "FAIL build of the reference"; exit 1; }
timeout 1800 python3 -I "$D/tests/run.py" "$scratch/cccache" "$scratch/cache_ref" "$ftlc/build/stage2" "$scratch/t"
