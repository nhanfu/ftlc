#!/bin/sh
# check.sh: builds ccmacho with ruxc (verified, no --allow-unverified) and checks that it writes the arm64 macOS
# executables of FTLC's cross compiler byte for byte. Each program of tests/src is compiled by FTLC (-O0, -O3, and -O0
# with FTLC_SYMS=1 for the local symbols), its file is read back as an image by tests/extract.py, and ccmacho must write
# the same file. Then the bad inputs: no argument, a missing image, a truncated image.
#
#   FTLC_A64_MACOS=/path/to/cross-a64-macos sh rux/ccmacho/check.sh
#
# FTLC_A64_MACOS is the FTLC 0.4.28 compiler for arm64 macOS, built from its source (build/cross-a64-macos in FTLC's
# build.md, with -DFTL_ARCH_A64 -DFTL_OS_MACOS). It is the reference; it is run with FTLC_NOCACHE=1.
# RUL_LANG is the Rux checkout (rux/build/ruxc). TMPDIR is where the scratch files go.
set -u

ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
cd "$ROOT" || exit 1

RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
FTLC_A64_MACOS=${FTLC_A64_MACOS:?set FTLC_A64_MACOS to the FTLC arm64 macOS cross compiler}
export RUL_LANG TMPDIR

WORK=$(mktemp -d "$TMPDIR/ccmacho-check.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT HUP INT TERM
mkdir -p "$WORK/ref" "$WORK/out"

"$RUL_LANG/rux/build/ruxc" --lib="$ROOT/rux" rux/ccmacho/ccmacho.rux "$WORK/ccmacho" || { echo "FAIL build"; exit 1; }

pass=0
fail=0
check() {
  # check NAME: the reference $WORK/ref/NAME.macho, written back by ccmacho from its image
  name=$1
  if ! python3 -I rux/ccmacho/tests/extract.py "$WORK/ref/$name.macho" "$WORK/$name.img"; then
    echo "FAIL extract $name"; fail=$((fail + 1)); return
  fi
  if ! "$WORK/ccmacho" "$WORK/$name.img" "$WORK/out/$name.macho"; then
    echo "FAIL ccmacho $name"; fail=$((fail + 1)); return
  fi
  if cmp -s "$WORK/out/$name.macho" "$WORK/ref/$name.macho"; then
    pass=$((pass + 1))
  else
    echo "FAIL bytes $name"; cmp "$WORK/out/$name.macho" "$WORK/ref/$name.macho" | head -1
    fail=$((fail + 1))
  fi
}

for src in rux/ccmacho/tests/src/*.c; do
  base=$(basename "$src" .c)
  FTLC_NOCACHE=1 "$FTLC_A64_MACOS" -O0 -o "$WORK/ref/$base.macho" "$src" || { echo "FAIL ftlc $base"; exit 1; }
  check "$base"
  FTLC_NOCACHE=1 "$FTLC_A64_MACOS" -O3 -o "$WORK/ref/${base}_O3.macho" "$src" || { echo "FAIL ftlc $base -O3"; exit 1; }
  check "${base}_O3"
  FTLC_SYMS=1 FTLC_NOCACHE=1 "$FTLC_A64_MACOS" -O0 -o "$WORK/ref/${base}_syms.macho" "$src" || { echo "FAIL ftlc $base syms"; exit 1; }
  check "${base}_syms"
done

# bad inputs: exit 2 for the usage, 1 for a missing or truncated image
"$WORK/ccmacho" > /dev/null 2>&1
if [ $? -eq 2 ]; then pass=$((pass + 1)); else echo "FAIL usage"; fail=$((fail + 1)); fi
"$WORK/ccmacho" "$WORK/none.img" "$WORK/out/none.macho" > /dev/null 2>&1
if [ $? -eq 1 ]; then pass=$((pass + 1)); else echo "FAIL missing image"; fail=$((fail + 1)); fi
head -c 300 "$WORK/ret7.img" > "$WORK/short.img" 2>/dev/null || true
python3 -I rux/ccmacho/tests/extract.py "$WORK/ref/ret7.macho" "$WORK/ret7.img"
head -c 300 "$WORK/ret7.img" > "$WORK/short.img"
"$WORK/ccmacho" "$WORK/short.img" "$WORK/out/short.macho" > /dev/null 2>&1
if [ $? -eq 1 ]; then pass=$((pass + 1)); else echo "FAIL truncated image"; fail=$((fail + 1)); fi

echo "ccmacho: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
