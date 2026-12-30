#!/bin/sh
# Builds the lowering-only reference tool from a read-only FTLC 0.4.28 source tree.
# FTLC's own sources are included unchanged; this harness provides main and
# replaces IR::optimize so the driver prints the module straight after lowering.
# usage: build.sh [FTLC_SRC_TREE [OUT_BINARY]]
# FTLC_SRC may also be set in the environment.  The default output is
# ../../../../_run/lower-ref beside this worktree (override with LOWER_REF_OUT).
set -e
here=$(cd "$(dirname "$0")" && pwd)
src=${1:-${FTLC_SRC:-/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base}}
out=${2:-${LOWER_REF_OUT:-$here/../../../../_run/lower-ref}}
mkdir -p "$(dirname "$out")"
flags="-std=c++23 -O1 -w -DFTL_ARCH_X64 -DFTL_OS_LINUX"
g++ $flags -I"$src/src" -I"$src/build/gen" -I"$src/src/front" -I"$src/src/support" -I"$src/src" \
    -iquote "$src/src" "$here/lower_ref.cpp" -static -o "$out"
echo "built $out"
