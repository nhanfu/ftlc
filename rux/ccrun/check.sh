#!/bin/sh
# Compares ccrun.rux with `ftlc run` and `ftlc --diff-opt` of a real ftlc.
# usage: FTLC=/path/to/ftlc check.sh [TEST...]   (default: every tests/*.sh)
# RUL_LANG must name the Rux checkout, built with bash rux/bootstrap.sh. Scratch files go to $TMPDIR (set it to a
# private directory). VERBOSE=1 prints the differences.
#
# Each test is a shell script that runs ftlc commands with `t` (tests/lib.inc). It runs twice, once
# with FTLC itself and once with ccrun (which starts the same FTLC to compile), in a new directory of the same name
# with its own empty cache and TMPDIR. Compared: the stdout, the stderr and the exit status of every command, and
# every file left behind (cache, temporary directories): type, mode, name and content. The content of the cache's
# m/ files is left out: it holds inode numbers and times of the sources.
D=$(cd "$(dirname "$0")" && pwd) || exit 2
root=${RUL_LANG:?set RUL_LANG to the Rux checkout, built with bash rux/bootstrap.sh}
ref=${FTLC:?set FTLC to the ftlc to compare with}
[ -x "$ref" ] || { echo "not executable: $ref" >&2; exit 2; }
scratch=${TMPDIR:-/tmp}/ccrun-check.$$
mkdir -p "$scratch" || exit 2
scratch=$(cd "$scratch" && pwd -P) || exit 2
trap 'rm -rf "$scratch"' EXIT
timeout 600 "$root/rux/build/ruxc" --lib="$D" "$D/ccrun.rux" "$scratch/ccrun" || { echo "FAIL build ccrun"; exit 1; }

FTLC=$(cd "$(dirname "$ref")" && pwd -P)/$(basename "$ref")
export FTLC
unset FTLC_CACHE FTLC_NOCACHE FTLC_CACHE_SIZE FTLC_RUN_CACHE_MAX FTLC_DIFF_TIMEOUT FORCE_COLOR NO_COLOR XDG_CACHE_HOME

tree_sig() {
  ( cd "$1" && find . -mindepth 1 -printf '%y %m %n %p %l\n' | LC_ALL=C sort
    find . -type f ! -path './cache*/m/*' ! -path './log/*' -exec sha256sum {} + | LC_ALL=C sort -k2 )
}

# one FILE COMMAND KEEP: runs the test with the command, and moves its directory to KEEP
one() {
  mkdir -p "$scratch/w/log" "$scratch/w/tmp" "$scratch/w/home" || exit 2
  ( cd "$scratch/w" || exit 2
    F=$2 W=$scratch/w TMPDIR=$scratch/w/tmp HOME=$scratch/w/home FTLC_CACHE_DIR=$scratch/w/cache
    export F W TMPDIR HOME FTLC_CACHE_DIR
    . "$D/tests/lib.inc"
    . "$1" ) < /dev/null > "$scratch/script.out" 2>&1
  [ ! -s "$scratch/script.out" ] || { echo "test script output:"; cat "$scratch/script.out"; }
  mv "$scratch/w" "$3"
}

names=""
for a in "$@"; do
  [ -f "$D/tests/$a.sh" ] || { echo "no such test: $a" >&2; exit 2; }
  names="$names $a"
done
if [ -z "$names" ]; then
  for f in "$D"/tests/*.sh; do names="$names $(basename "$f" .sh)"; done
fi

pass=0; fail=0; cmds=0
for name in $names; do
  rm -rf "$scratch/ref" "$scratch/rux"
  one "$D/tests/$name.sh" "$FTLC" "$scratch/ref"
  one "$D/tests/$name.sh" "$scratch/ccrun" "$scratch/rux"
  tree_sig "$scratch/ref" > "$scratch/ref.tree"
  tree_sig "$scratch/rux" > "$scratch/rux.tree"
  n=$(grep -c '^status ' "$scratch/ref/log/status")
  cmds=$((cmds + n))
  diff -a -r "$scratch/ref/log" "$scratch/rux/log" > "$scratch/log.diff" 2>&1; l=$?
  diff "$scratch/ref.tree" "$scratch/rux.tree" > "$scratch/tree.diff"; f=$?
  if [ "$n" -gt 0 ] && [ "$l" -eq 0 ] && [ "$f" -eq 0 ]; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1))
    echo "FAIL $name"
    [ -z "$VERBOSE" ] || cat "$scratch/log.diff" "$scratch/tree.diff" | cut -c1-300 | head -60
  fi
done
echo "ccrun: $pass same, $fail different ($cmds commands)"
[ "$fail" -eq 0 ]
