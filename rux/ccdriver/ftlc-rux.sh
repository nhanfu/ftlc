#!/bin/sh
# ftlc-rux.sh FILE.c -o OUT [-O0|-O1]: compile one C file through the Rux pipeline
# (rux/pp | rux/ccsema/lower/lower.rux | IR passes at -O1 | rux/ccemit), then as and ld.

set -u

usage() {
  echo "usage: ftlc-rux.sh FILE.c -o OUT [-O0|-O1]" >&2
  exit 2
}

ROOT=$(cd "$(dirname "$0")/../.." && pwd) || exit 2
RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
RUXC="$RUL_LANG/rux/build/ruxc"
TMPDIR=${TMPDIR:-/tmp}
BUILD=${FTLC_RUX_BUILD:-$TMPDIR/ftlc-rux-build}

FILE=
OUT=
OPT=-O0
while [ $# -gt 0 ]; do
  case $1 in
    -O0) OPT=-O0; shift ;;
    -O1) OPT=-O1; shift ;;
    -o)
      [ $# -ge 2 ] || usage
      OUT=$2
      shift 2
      ;;
    -o*)
      OUT=${1#-o}
      shift
      ;;
    -*)
      usage
      ;;
    *)
      [ -z "$FILE" ] || usage
      FILE=$1
      shift
      ;;
  esac
done
[ -n "$FILE" ] && [ -n "$OUT" ] || usage

mkdir -p "$BUILD" "$TMPDIR" || exit 2

is_stale() {
  bin=$1
  shift
  [ -x "$bin" ] || return 0
  [ -n "$(find "$@" -name '*.rux' -newer "$bin" -print -quit 2>/dev/null)" ]
}

build_prog() {
  name=$1
  src=$2
  shift 2
  bin="$BUILD/$name"
  if is_stale "$bin" "$@"; then
    tmp="$bin.tmp.$$"
    if ! "$RUXC" --lib="$ROOT/rux" "$src" "$tmp"; then
      rm -f "$tmp"
      exit 2
    fi
    mv "$tmp" "$bin" || exit 2
  fi
}

build_prog pp "$ROOT/rux/pp/pp.rux" "$ROOT/rux/pp"
build_prog lower "$ROOT/rux/ccsema/lower/lower.rux" "$ROOT/rux/ccsema" "$ROOT/rux/ccast" "$ROOT/rux/irlib"
build_prog ccemit "$ROOT/rux/ccemit/ccemit.rux" "$ROOT/rux/ccemit" "$ROOT/rux/irlib" "$ROOT/rux/ccast/fnum.rux"
build_prog meta "$ROOT/rux/ccdriver/meta.rux" "$ROOT/rux/ccdriver/parts" "$ROOT/rux/ccast"
build_prog pf "$ROOT/rux/ccdriver/pf.rux" "$ROOT/rux/ccdriver/pf.rux"
build_prog va "$ROOT/rux/ccdriver/va.rux" "$ROOT/rux/ccdriver/va.rux"

pass_src() {
  case $1 in
    ccfn-*) echo "$ROOT/rux/$1/${1#ccfn-}.rux" ;;
    ccir-*) echo "$ROOT/rux/$1/$1.rux" ;;
    *) return 1 ;;
  esac
}

build_pass() {
  name=$1
  src=$(pass_src "$name") || exit 2
  build_prog "p_$name" "$src" "$(dirname "$src")" "$ROOT/rux/irlib"
}

run_pass() {
  pname=$1
  src=$(pass_src "$pname") || exit 2
  build_pass "$pname"
  tmp="$WORK/pass.$pname.ir"
  rc=0
  if grep -q '^use irlib.ir' "$src" || grep -q 'irref-full\|W_IRREF\|G_FULL' "$src"; then
    { cat "$WORK/unit.meta" "$WORK/unit.ir"; } | "$BUILD/p_$pname" > "$tmp" || rc=$?
  else
    "$BUILD/p_$pname" < "$WORK/unit.ir" > "$tmp" || rc=$?
  fi
  if [ "$rc" -ne 0 ]; then
    rm -f "$tmp"
    return 0
  fi
  mv "$tmp" "$WORK/unit.ir" || exit 2
  return 0
}

opt_passes() {
  if [ -n "${FTLC_RUX_PASSES+x}" ]; then
    printf '%s\n' "$FTLC_RUX_PASSES" | tr ' ' '\n' | sed '/^$/d'
    return 0
  fi
  cat <<'EOF_PASSES'
ccir-constants
ccir-mem2reg
ccfn-lower_bit_builtins
ccfn-lower_mem_builtins
ccfn-simplify_cfg
ccfn-fold_constant_branches
ccir-branches
ccfn-fold_known_compares
ccfn-eliminate_dead_code
ccfn-fold_ranged_checks
ccir-tailrec
ccfn-hoist_loop_invariants
ccfn-thread_constant_branches
ccfn-widen_counted_extensions
ccfn-propagate_equalities
ccfn-combine_byte_loads
ccfn-combine_byte_stores
ccfn-merge_loop_entries
ccfn-retire_narrow_counters
ccfn-phi_join_reloads
ccfn-promote_loop_loads
ccfn-forward_stores_through_joins
ccfn-widen_sign_extensions
ccfn-fold_known_compares
ccfn-eliminate_dead_code
ccir-jumpthread
ccfn-fold_loop_bound_compares
ccfn-fold_ranged_checks
ccfn-eliminate_dead_stores
ccfn-fold_dominated_branches
ccfn-combine_byte_loads
ccfn-reassociate_loop_chains
ccfn-reassociate_by_height
ccfn-split_combined_stores
ccfn-split_reloaded_copies
ccfn-reduce_counter_products
ccfn-rebase_latch_counters
ccir-extend
ccfn-fold_three_way_compares
ccir-jumpthread
ccfn-sink_increments
ccfn-merge_select_diamonds
ccfn-merge_constant_stores
ccfn-fold_fresh_local_loads
ccfn-eliminate_dead_code
ccfn-merge_zero_stores
ccfn-merge_duplicate_phis
ccfn-expand_ovf
ccfn-test_remainders_by_mask
ccfn-sink_into_arms
ccfn-narrow_floats
ccfn-drop_stores_of_loaded_values
ccfn-sink_single_uses
ccir-switch
EOF_PASSES
}

START_OBJ="$BUILD/start.o"
if [ ! -f "$START_OBJ" ] || [ "$ROOT/rux/ccemit/start.s" -nt "$START_OBJ" ]; then
  tmp="$START_OBJ.tmp.$$"
  if ! as -o "$tmp" "$ROOT/rux/ccemit/start.s"; then
    rm -f "$tmp"
    exit 2
  fi
  mv "$tmp" "$START_OBJ" || exit 2
fi

WORK=$(mktemp -d "$TMPDIR/ftlc-rux.XXXXXX") || exit 2
trap 'rm -rf "$WORK"' EXIT HUP INT TERM

fail() {
  rc=$1
  rm -f "$OUT"
  exit "$rc"
}

srcdir=$(dirname "$FILE")
"$BUILD/pp" --predef "$ROOT/rux/ccast/inc/predef-c.txt" \
  -I "$srcdir" -I "$ROOT/rux/ccast/inc" \
  -I /usr/include/x86_64-linux-gnu -I /usr/include \
  "$FILE" > "$WORK/unit.i" || fail $?
sed '/^#/d' "$WORK/unit.i" > "$WORK/unit.c" || fail $?
"$BUILD/pf" < "$WORK/unit.c" > "$WORK/unit.pf.c" || fail $?
"$BUILD/lower" < "$WORK/unit.pf.c" > "$WORK/unit.raw.ir" || fail $?
sed -E 's/@__rux_pf_[0-9]+/@printf/g' "$WORK/unit.raw.ir" > "$WORK/unit.ir" || fail 2
"$BUILD/meta" < "$WORK/unit.c" > "$WORK/unit.meta" || fail $?
cp "$WORK/unit.ir" "$WORK/unit.orig.ir" || fail 2
if [ "$OPT" = "-O1" ]; then
  for p in $(opt_passes); do
    run_pass "$p" || fail $?
  done
fi
"$BUILD/va" < "$WORK/unit.ir" > "$WORK/unit.va.ir" || fail $?
mv "$WORK/unit.va.ir" "$WORK/unit.ir" || fail 2
CEMIT_FLAGS=
if [ "$OPT" = "-O1" ]; then
  CEMIT_FLAGS=--regalloc
fi
cat "$WORK/unit.meta" "$WORK/unit.ir" > "$WORK/unit.full.ir" || fail 2
if ! "$BUILD/ccemit" $CEMIT_FLAGS < "$WORK/unit.full.ir" > "$WORK/unit.s" 2>/dev/null; then
  if [ "$OPT" = "-O1" ] && ! cmp -s "$WORK/unit.ir" "$WORK/unit.orig.ir"; then
    "$BUILD/va" < "$WORK/unit.orig.ir" > "$WORK/unit.orig.va.ir" || fail $?
    cat "$WORK/unit.meta" "$WORK/unit.orig.va.ir" > "$WORK/unit.full.ir" || fail 2
    "$BUILD/ccemit" $CEMIT_FLAGS < "$WORK/unit.full.ir" > "$WORK/unit.s" || fail $?
  else
    "$BUILD/ccemit" $CEMIT_FLAGS < "$WORK/unit.full.ir" > "$WORK/unit.s" || fail $?
  fi
fi
as -o "$WORK/unit.o" "$WORK/unit.s" || fail $?
ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$OUT" "$START_OBJ" "$WORK/unit.o" -lc -lm || fail $?
exit 0
