#!/bin/sh
# Builds the reference harness (ref/harness.cpp) against FTLC's semver.h, read from an FTLC source tree.
# usage: build.sh FTLC_SRC_TREE OUT_BINARY
set -e
src="$1"; out="$2"
here=$(cd "$(dirname "$0")" && pwd)
g++ -std=c++23 -O1 -Wall -I"$src/src" "$here/harness.cpp" -o "$out"
