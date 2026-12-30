#!/bin/sh
# Check the Rux declaration parser decl.rux against the FTLC corpus (rux/ccparse-corpus: each corpus/NAME.c must give
# expected/NAME.expected byte for byte). A file the parser does not cover must end it with status 3 and print nothing;
# run.sh reports those as unsupported and exits 3 when they are the only failures.
# usage: check.sh
#   RUL_LANG is the Rux checkout (rul-lang) with rux/build/ruxc; it defaults to the develop-merge worktree.
#   Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:-/home/nhanjs/projects/rul-wt/develop-merge}
scratch=${TMPDIR:-/tmp}/decl-check.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
timeout 900 "$root/rux/build/ruxc" --lib="$here/../.." "$here/decl.rux" "$scratch/decl" || { echo "FAIL build"; exit 2; }
sh "$here/../../ccparse-corpus/run.sh" "$scratch/decl"
