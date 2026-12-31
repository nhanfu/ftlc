#!/bin/sh
# rux/ccfn-fold_exception_flag/check.sh BIN: compare the port BIN with FTLC's fold_exception_flag on the C corpus (cmp.sh,
# full format) and on this folder's C++ tests (which cmp.sh does not glob). Needs the reference tree in _run.
S=/home/nhanjs/projects/ftlc-oc/_run
here=$(cd "$(dirname "$0")" && pwd)
bin=$1
[ -n "$bin" ] || { echo "usage: check.sh PORT_BINARY"; exit 2; }
FULL=1 EXTRA="$here/tests" "$S/cmp.sh" fold_exception_flag "$bin"
FULL=1 sh "$here/cmp-any.sh" fold_exception_flag "$bin" "$here"/tests/*.cpp
