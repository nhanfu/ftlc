#!/bin/sh
# check.sh: builds ccpe with ruxc (verified, no --allow-unverified) and checks that it writes the x86-64 Windows
# executables of FTLC's cross compiler byte for byte. Each program of tests/src is compiled by FTLC (-O0, -O3, -O0 with
# FTLC_SYMS=1 for the local symbols, and -O0 -mwindows for the GUI subsystem), its file is read back as an image by
# tests/extract.py, and ccpe must write the same file. Then the bad inputs: no argument, a missing image, a truncated
# image.
#
#   FTLC_X64_WINDOWS=/path/to/cross-x64-windows sh rux/ccpe/check.sh
#
# FTLC_X64_WINDOWS is the FTLC 0.4.28 compiler for x86-64 Windows, built from its source (build/cross-x64-windows in
# FTLC's build.md, with -DFTL_ARCH_X64 -DFTL_OS_WINDOWS). It is the reference; it is run with FTLC_NOCACHE=1.
# RUL_LANG is the Rux checkout (rux/build/ruxc). TMPDIR is where the scratch files go.
set -u

ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 1
cd "$ROOT" || exit 1

RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
TMPDIR=${TMPDIR:-/tmp}
FTLC_X64_WINDOWS=${FTLC_X64_WINDOWS:?set FTLC_X64_WINDOWS to the FTLC x86-64 Windows cross compiler}
export RUL_LANG TMPDIR

WORK=$(mktemp -d "$TMPDIR/ccpe-check.XXXXXX") || exit 1
trap 'rm -rf "$WORK"' EXIT HUP INT TERM
mkdir -p "$WORK/ref" "$WORK/out"

"$RUL_LANG/rux/build/ruxc" --lib="$ROOT/rux" rux/ccpe/ccpe.rux "$WORK/ccpe" || { echo "FAIL build"; exit 1; }

pass=0
fail=0
check() {
  # check NAME: the reference $WORK/ref/NAME.exe, written back by ccpe from its image
  name=$1
  if ! python3 -I rux/ccpe/tests/extract.py "$WORK/ref/$name.exe" "$WORK/$name.pimg"; then
    echo "FAIL extract $name"; fail=$((fail + 1)); return
  fi
  if ! "$WORK/ccpe" "$WORK/$name.pimg" "$WORK/out/$name.exe"; then
    echo "FAIL ccpe $name"; fail=$((fail + 1)); return
  fi
  if cmp -s "$WORK/out/$name.exe" "$WORK/ref/$name.exe"; then
    pass=$((pass + 1))
  else
    echo "FAIL bytes $name"; cmp "$WORK/out/$name.exe" "$WORK/ref/$name.exe" | head -1
    fail=$((fail + 1))
  fi
}

for src in rux/ccpe/tests/src/*.c; do
  base=$(basename "$src" .c)
  FTLC_NOCACHE=1 "$FTLC_X64_WINDOWS" -O0 -o "$WORK/ref/$base.exe" "$src" || { echo "FAIL ftlc $base"; exit 1; }
  check "$base"
  FTLC_NOCACHE=1 "$FTLC_X64_WINDOWS" -O3 -o "$WORK/ref/${base}_O3.exe" "$src" || { echo "FAIL ftlc $base -O3"; exit 1; }
  check "${base}_O3"
  FTLC_SYMS=1 FTLC_NOCACHE=1 "$FTLC_X64_WINDOWS" -O0 -o "$WORK/ref/${base}_syms.exe" "$src" || { echo "FAIL ftlc $base syms"; exit 1; }
  check "${base}_syms"
  FTLC_NOCACHE=1 "$FTLC_X64_WINDOWS" -O0 -mwindows -o "$WORK/ref/${base}_gui.exe" "$src" || { echo "FAIL ftlc $base gui"; exit 1; }
  check "${base}_gui"
done

# bad inputs: exit 2 for the usage, 1 for a missing or truncated image
"$WORK/ccpe" > /dev/null 2>&1
if [ $? -eq 2 ]; then pass=$((pass + 1)); else echo "FAIL usage"; fail=$((fail + 1)); fi
"$WORK/ccpe" "$WORK/none.pimg" "$WORK/out/none.exe" > /dev/null 2>&1
if [ $? -eq 1 ]; then pass=$((pass + 1)); else echo "FAIL missing image"; fail=$((fail + 1)); fi
python3 -I rux/ccpe/tests/extract.py "$WORK/ref/ret7.exe" "$WORK/ret7.pimg"
head -c 300 "$WORK/ret7.pimg" > "$WORK/short.pimg"
"$WORK/ccpe" "$WORK/short.pimg" "$WORK/out/short.exe" > /dev/null 2>&1
if [ $? -eq 1 ]; then pass=$((pass + 1)); else echo "FAIL truncated image"; fail=$((fail + 1)); fi

echo "ccpe: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
