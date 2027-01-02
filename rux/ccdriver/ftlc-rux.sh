#!/bin/sh
# ftlc-rux.sh: a C compiler driver for the Rux pipeline.
#
#   ftlc-rux.sh [options] FILE...
#
# Inputs may be .c sources, .s assembly files or .o objects. Without -c,
# -S or -E the inputs are compiled and linked into one program (a.out by
# default). Options:
#   -c            compile to .o files, do not link
#   -S            compile to .s assembly files, do not assemble or link
#   -E            preprocess only
#   -o FILE       output path (or basename output for a single input)
#   -I DIR        add an include directory
#   -D NAME[=V]   define a macro
#   -U NAME       undefine a macro
#   -O0           unoptimised (default)
#   -O1..-O3, -O  run the IR optimisation passes and --regalloc
#   -l NAME / -lNAME  link a library
#   -L DIR / -LDIR    add a library search directory
#
# The compiler stages are built with $RUL_LANG/rux/build/ruxc --lib=rux;
# no host C compiler is used. Assembly and linking use rux/ccasm and
# rux/ccelf; set FTLC_RUX_AS_LD=1 to compare with the host as and ld instead.

set -u

usage() {
  echo "usage: ftlc-rux.sh [-c|-S|-E] [-o OUT] [-O0|-O1|-O2|-O3] [-I DIR] [-D NAME[=VALUE]] [-U NAME] [-l LIB] [-L DIR] FILE..." >&2
  exit 2
}

case $0 in
  */*) SCRIPT_DIR=${0%/*} ;;
  *) SCRIPT_DIR=. ;;
esac
ROOT=$(cd "$SCRIPT_DIR/../.." && pwd) || exit 2
RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
RUXC="$RUL_LANG/rux/build/ruxc"
TMPDIR=${TMPDIR:-/tmp}
BUILD=${FTLC_RUX_BUILD:-$TMPDIR/ftlc-rux-build}
ASLD=${FTLC_RUX_AS_LD:-${FTLC_RUX_USE_AS_LD:-0}}
if [ -x /usr/bin/mawk ]; then AWK=/usr/bin/mawk; else AWK=awk; fi

[ -d "$BUILD" ] || mkdir -p "$BUILD" || exit 2
[ -d "$TMPDIR" ] || mkdir -p "$TMPDIR" || exit 2
if [ -x /usr/bin/rm ]; then RM=/usr/bin/rm; else RM=rm; fi

has_newer_rux() {
  local bin dir file sub base
  bin=$1
  dir=$2
  if [ -f "$dir" ]; then
    [ "$dir" -nt "$bin" ]
    return $?
  fi
  [ -d "$dir" ] || return 1
  for file in "$dir"/*.rux; do
    [ -f "$file" ] || continue
    [ "$file" -nt "$bin" ] && return 0
  done
  for sub in "$dir"/*/; do
    [ -d "$sub" ] || continue
    sub=${sub%/}
    [ -L "$sub" ] && continue
    base=${sub##*/}
    case $base in
      tests|corpus|inc|typing_tests) continue ;;
    esac
    has_newer_rux "$bin" "$sub" && return 0
  done
  return 1
}

is_stale() {
  local bin dir
  bin=$1
  shift
  [ -x "$bin" ] || return 0
  for dir in "$@"; do
    has_newer_rux "$bin" "$dir" && return 0
  done
  return 1
}

build_prog() {
  local name src bin tmp
  name=$1
  src=$2
  shift 2
  bin="$BUILD/$name"
  if is_stale "$bin" "$src" "$@"; then
    tmp="$bin.tmp.$$"
    if ! "$RUXC" --lib="$ROOT/rux" "$src" "$tmp"; then
      rm -f "$tmp"
      echo "ftlc-rux.sh: failed to build $name" >&2
      exit 2
    fi
    mv "$tmp" "$bin" || exit 2
  fi
}

pass_source() {
  case $1 in
    ccfn-*) PASS_SRC="$ROOT/rux/$1/${1#ccfn-}.rux" ;;
    ccir-*) PASS_SRC="$ROOT/rux/$1/$1.rux" ;;
    *) return 1 ;;
  esac
}

with_prog() {
  local action name pass src
  action=$1
  name=$2
  case $name in
    pp) "$action" pp "$ROOT/rux/pp/pp.rux" "$ROOT/rux/pp" ;;
    pf) "$action" pf "$ROOT/rux/ccdriver/pf.rux" "$ROOT/rux/ccdriver/pf.rux" ;;
    lower) "$action" lower "$ROOT/rux/ccsema/lower/lower.rux" "$ROOT/rux/ccsema" "$ROOT/rux/ccast" "$ROOT/rux/irlib" ;;
    ccemit) "$action" ccemit "$ROOT/rux/ccemit/ccemit.rux" "$ROOT/rux/ccemit" "$ROOT/rux/irlib" "$ROOT/rux/ccast/fnum.rux" ;;
    meta) "$action" meta "$ROOT/rux/ccdriver/meta.rux" "$ROOT/rux/ccdriver/parts" "$ROOT/rux/ccast" ;;
    minify) "$action" minify "$ROOT/rux/ccdriver/minify.rux" "$ROOT/rux/ccdriver/minify.rux" ;;
    irprep) "$action" irprep "$ROOT/rux/ccdriver/irprep.rux" "$ROOT/rux/ccdriver/irprep.rux" ;;
    irfin) "$action" irfin "$ROOT/rux/ccdriver/irfin.rux" "$ROOT/rux/ccdriver/irfin.rux" ;;
    va) "$action" va "$ROOT/rux/ccdriver/va.rux" "$ROOT/rux/ccdriver/va.rux" ;;
    zerofill) "$action" zerofill "$ROOT/rux/ccfn-merge_zero_fills/merge_zero_fills.rux" "$ROOT/rux/ccfn-merge_zero_fills" ;;
    negfold) "$action" negfold "$ROOT/rux/ccfn-fold_double_negations/fold_double_negations.rux" "$ROOT/rux/ccfn-fold_double_negations" ;;
    condfold) "$action" condfold "$ROOT/rux/ccfn-fold_constant_conditions/fold_constant_conditions.rux" "$ROOT/rux/ccfn-fold_constant_conditions" ;;
    profgen) "$action" profgen "$ROOT/rux/ccfn-instrument_profile/instrument_profile.rux" "$ROOT/rux/ccfn-instrument_profile" ;;
    noreturn) "$action" noreturn "$ROOT/rux/ccfn-infer_noreturn/infer_noreturn.rux" "$ROOT/rux/ccfn-infer_noreturn" "$ROOT/rux/irlib" ;;
    live) "$action" live "$ROOT/rux/ccfn-drop_uncalled_functions/drop_uncalled_functions.rux" "$ROOT/rux/ccfn-drop_uncalled_functions" ;;
    inline) "$action" inline "$ROOT/rux/ccdriver/inline.rux" "$ROOT/rux/ccdriver/inline.rux" "$ROOT/rux/irlib" ;;
    ccasm) "$action" ccasm "$ROOT/rux/ccasm/ccasm.rux" "$ROOT/rux/ccasm" ;;
    ccelf) "$action" ccelf "$ROOT/rux/ccelf/ccelf.rux" "$ROOT/rux/ccelf" ;;
    p_*)
      pass=${name#p_}
      pass_source "$pass" || exit 2
      src=$PASS_SRC
      "$action" "$name" "$src" "${src%/*}" "$ROOT/rux/irlib" "$ROOT/rux/irfn" "$ROOT/rux/irsimp" "$ROOT/rux/irsroa" "$ROOT/rux/irunroll" "$ROOT/rux/irslp" "$ROOT/rux/irvec"
      ;;
    *)
      echo "ftlc-rux.sh: unknown program $name" >&2
      exit 2
      ;;
  esac
}

check_prog_stale() {
  local name bin
  name=$1
  shift
  bin="$BUILD/$name"
  is_stale "$bin" "$@"
}

build_named() {
  with_prog build_prog "$1"
}

is_stale_named() {
  with_prog check_prog_stale "$1"
}

if [ "${FTLC_RUX_BUILD_WORKER:-0}" = 1 ]; then
  [ $# -eq 1 ] || exit 2
  build_named "$1"
  exit 0
fi

WORK=$(mktemp -d "$TMPDIR/ftlc-rux.XXXXXX") || exit 2
cleanup() {
  "$RM" -rf "$WORK"
}
trap cleanup EXIT HUP INT TERM
: > "$WORK/inputs"
: > "$WORK/pp.opts"
: > "$WORK/libs"
: > "$WORK/libdirs"
: > "$WORK/objects"

JOBS=
detect_jobs() {
  if [ -n "$JOBS" ]; then
    return 0
  fi
  JOBS=${FTLC_RUX_JOBS:-}
  if [ -z "$JOBS" ]; then
    if [ -f "$BUILD/.jobs" ]; then
      read -r JOBS < "$BUILD/.jobs" || JOBS=1
    else
      JOBS=$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 1)
      case $JOBS in ''|*[!0-9]*|0) JOBS=1 ;; esac
      JOBS=$((JOBS * 2))
      printf '%s\n' "$JOBS" > "$BUILD/.jobs" 2>/dev/null || :
    fi
  fi
  case $JOBS in ''|*[!0-9]*|0) JOBS=1 ;; esac
}

JOB_PIDS=
JOB_N=0
JOB_RC=0
wait_one() {
  local pid status
  [ "$JOB_N" -gt 0 ] || return 0
  set -- $JOB_PIDS
  pid=$1
  shift
  JOB_PIDS=$*
  JOB_N=$((JOB_N - 1))
  wait "$pid"
  status=$?
  if [ "$status" -ne 0 ] && [ "$JOB_RC" -eq 0 ]; then
    JOB_RC=$status
  fi
  return 0
}

wait_jobs() {
  while [ "$JOB_N" -gt 0 ]; do
    wait_one
  done
  if [ "$JOB_RC" -ne 0 ]; then
    local rc
    rc=$JOB_RC
    JOB_RC=0
    exit "$rc"
  fi
}

queue_job() {
  [ -n "$JOBS" ] || JOBS=1
  JOB_PIDS="$JOB_PIDS $1"
  JOB_N=$((JOB_N + 1))
  if [ "$JOB_N" -ge "$JOBS" ]; then
    wait_one
  fi
}

build_parallel() {
  local name list rc
  [ $# -gt 0 ] || return 0
  list="$WORK/build.list"
  : > "$list" || exit 2
  for name in "$@"; do
    if is_stale_named "$name"; then
      printf '%s\n' "$name" >> "$list" || exit 2
    fi
  done
  if [ ! -s "$list" ]; then
    return 0
  fi
  detect_jobs
  FTLC_RUX_BUILD_WORKER=1 FTLC_RUX_BUILD="$BUILD" RUL_LANG="$RUL_LANG" \
    xargs -P "$JOBS" -n 1 sh "$ROOT/rux/ccdriver/ftlc-rux.sh" < "$list"
  rc=$?
  if [ "$rc" -ne 0 ]; then
    exit 2
  fi
  return 0
}

MODE=link
OUT=
OPT_LEVEL=0
NINPUTS=0
PROFGEN=0
PROFPATH=

while [ $# -gt 0 ]; do
  case $1 in
    -c) MODE=compile; shift ;;
    -S) MODE=asm; shift ;;
    -E) MODE=pre; shift ;;
    -o)
      [ $# -ge 2 ] || usage
      OUT=$2
      shift 2
      ;;
    -o*) OUT=${1#-o}; shift ;;
    -O0) OPT_LEVEL=0; shift ;;
    -O) OPT_LEVEL=1; shift ;;
    -O1|-O2|-O3|-Os|-Oz|-Ofast|-Og) OPT_LEVEL=1; shift ;;
    -O*) OPT_LEVEL=1; shift ;;
    -I)
      [ $# -ge 2 ] || usage
      printf '%s\n' "-I$2" >> "$WORK/pp.opts"
      shift 2
      ;;
    -I*) printf '%s\n' "$1" >> "$WORK/pp.opts"; shift ;;
    -D)
      [ $# -ge 2 ] || usage
      printf '%s\n' "-D$2" >> "$WORK/pp.opts"
      shift 2
      ;;
    -D*) printf '%s\n' "$1" >> "$WORK/pp.opts"; shift ;;
    -U)
      [ $# -ge 2 ] || usage
      printf '%s\n' "-U$2" >> "$WORK/pp.opts"
      shift 2
      ;;
    -U*) printf '%s\n' "$1" >> "$WORK/pp.opts"; shift ;;
    -l)
      [ $# -ge 2 ] || usage
      printf '%s\n' "-l$2" >> "$WORK/libs"
      shift 2
      ;;
    -l*) printf '%s\n' "$1" >> "$WORK/libs"; shift ;;
    -L)
      [ $# -ge 2 ] || usage
      printf '%s\n' "-L$2" >> "$WORK/libdirs"
      shift 2
      ;;
    -L*) printf '%s\n' "$1" >> "$WORK/libdirs"; shift ;;
    -std)
      [ $# -ge 2 ] || usage
      printf '%s\n' "-std=$2" >> "$WORK/pp.opts"
      shift 2
      ;;
    -std=*|-ansi) printf '%s\n' "$1" >> "$WORK/pp.opts"; shift ;;
    -g|-w|-pipe|-pedantic|-pedantic-errors|-pthread|-static|-s|-ffreestanding|-fno-builtin|\
    -Wall|-Wextra|-Werror|-W*) shift ;;
    -fprofile-generate) PROFGEN=1; shift ;;
    -fprofile-generate=*)
      PROFGEN=1
      PROFPATH=${1#-fprofile-generate=}
      case $PROFPATH in ''|/*) ;; *) PROFPATH=$PWD/$PROFPATH ;; esac
      shift
      ;;
    -f*) shift ;;
    --) shift
        while [ $# -gt 0 ]; do
          printf '%s\n' "$1" >> "$WORK/inputs"
          NINPUTS=$((NINPUTS + 1))
          shift
        done
        ;;
    -*) usage ;;
    *)
      printf '%s\n' "$1" >> "$WORK/inputs"
      NINPUTS=$((NINPUTS + 1))
      shift
      ;;
  esac
done

[ "$NINPUTS" -gt 0 ] || usage
if [ "$NINPUTS" -gt 1 ]; then
  detect_jobs
fi
if [ -n "$OUT" ] && [ "$NINPUTS" -gt 1 ] && [ "$MODE" != "link" ]; then
  echo "ftlc-rux.sh: cannot specify -o with -$MODE and multiple input files" >&2
  exit 2
fi

ensure_pp() {
  if [ -z "${PROGRAMS_PP:-}" ]; then
    build_parallel pp
    PROGRAMS_PP=1
  fi
}

PASS_DIRS=
prepare_passes() {
  local p src fullset
  [ -f "$WORK/pass.names" ] && return 0
  opt_passes > "$WORK/pass.names" || exit 2
  : > "$WORK/pass.srcs" || exit 2
  set --
  while IFS= read -r p; do
    [ -n "$p" ] || continue
    pass_source "$p" || exit 2
    src=$PASS_SRC
    printf '%s %s\n' "$p" "$src" >> "$WORK/pass.srcs" || exit 2
    PASS_DIRS="$PASS_DIRS ${src%/*}"
    set -- "$@" "$src"
  done < "$WORK/pass.names"
  if [ $# -gt 0 ]; then
    grep -l -E '^use irlib\.ir|irref-full|W_IRREF|G_FULL' "$@" \
      > "$WORK/pass.full" 2>/dev/null || :
  else
    : > "$WORK/pass.full"
  fi
  fullset=
  while IFS= read -r src; do
    fullset="$fullset|$src|"
  done < "$WORK/pass.full"
  : > "$WORK/passes" || exit 2
  while read -r p src; do
    case $fullset in
      *"|$src|"*) printf '%s full\n' "$p" ;;
      *) printf '%s plain\n' "$p" ;;
    esac
  done < "$WORK/pass.srcs" > "$WORK/passes" || exit 2
}

sources_newer_than_stamp() {
  local f
  for f in "$ROOT"/rux/ccdriver/ftlc-rux.sh \
           "$ROOT"/rux/pp/*.rux "$ROOT"/rux/pp/parts/*.rux \
           "$ROOT"/rux/ccdriver/*.rux "$ROOT"/rux/ccdriver/parts/*.rux \
           "$ROOT"/rux/ccsema/*.rux "$ROOT"/rux/ccsema/lower/*.rux \
           "$ROOT"/rux/ccast/*.rux "$ROOT"/rux/irlib/*.rux \
           "$ROOT"/rux/ccemit/*.rux "$ROOT"/rux/ccemit/parts/*.rux \
           "$ROOT"/rux/ccasm/*.rux "$ROOT"/rux/ccelf/*.rux \
           "$ROOT"/rux/ccfn-*/*.rux "$ROOT"/rux/ccir-*/*.rux \
           "$ROOT"/rux/irfn/*.rux "$ROOT"/rux/irsimp/*.rux "$ROOT"/rux/irsroa/*.rux "$ROOT"/rux/irunroll/*.rux "$ROOT"/rux/irslp/*.rux "$ROOT"/rux/irvec/*.rux; do
    [ -f "$f" ] || continue
    [ "$f" -nt "$BUILD/.compiler.stamp" ] && return 0
  done
  return 1
}

ensure_compiler() {
  local extra p b
  if [ -n "${PROGRAMS_COMPILER:-}" ]; then
    return 0
  fi
  b=fresh
  [ -f "$BUILD/.compiler.stamp" ] || b=stale
  for p in pp pf lower ccemit meta minify irprep irfin condfold noreturn live zerofill negfold profgen ccasm ccelf; do
    [ -x "$BUILD/$p" ] || { b=stale; break; }
  done
  if [ "$b" = fresh ] && [ "$OPT_LEVEL" -ge 1 ]; then
    [ -x "$BUILD/inline" ] || b=stale
    if [ "$b" = fresh ]; then
      [ -f "$BUILD/pass.tags" ] || b=stale
      if [ "$b" = fresh ]; then
        while read -r p b2; do
          [ -n "$p" ] || continue
          [ -x "$BUILD/p_$p" ] || { b=stale; break; }
        done < "$BUILD/pass.tags"
      fi
    fi
  fi
  if [ "$b" = fresh ]; then
    sources_newer_than_stamp && b=stale
  fi
  # a pass list of the caller's own is not the one pass.tags records
  if [ "$OPT_LEVEL" -ge 1 ] && [ -n "${FTLC_RUX_PASSES+x}" ]; then
    b=stale
  fi
  if [ "$b" = fresh ]; then
    if [ "$OPT_LEVEL" -ge 1 ]; then
      : > "$WORK/passes" || exit 2
      while read -r p b2; do
        [ -n "$p" ] || continue
        printf '%s %s\n' "$p" "$b2"
      done < "$BUILD/pass.tags" > "$WORK/passes" || exit 2
    fi
    PROGRAMS_COMPILER=1
    return 0
  fi
  extra=
  if [ "$OPT_LEVEL" -ge 1 ]; then
    prepare_passes
    extra=" inline"
    while IFS= read -r p; do
      [ -n "$p" ] || continue
      case " $extra " in
        *" p_$p "*) ;;
        *) extra="$extra p_$p" ;;
      esac
    done < "$WORK/pass.names"
  fi
  build_parallel pp pf lower ccemit meta minify irprep irfin condfold noreturn live zerofill negfold profgen ccasm ccelf $extra
  if [ "$OPT_LEVEL" -ge 1 ] && [ -z "${FTLC_RUX_PASSES+x}" ]; then
    cp "$WORK/passes" "$BUILD/pass.tags" || exit 2
  else
    # -O0 (or an override list) leaves the passes as they were: the next optimising build must look at them again
    rm -f "$BUILD/pass.tags"
  fi
  : > "$BUILD/.compiler.stamp" || exit 2
  PROGRAMS_COMPILER=1
}

build_pass() {
  local name src
  name=$1
  [ -x "$BUILD/p_$name" ] && return 0
  pass_source "$name" || exit 2
  src=$PASS_SRC
  build_prog "p_$name" "$src" "${src%/*}" "$ROOT/rux/irlib" "$ROOT/rux/irfn" "$ROOT/rux/irsimp" "$ROOT/rux/irsroa" "$ROOT/rux/irunroll" "$ROOT/rux/irslp" "$ROOT/rux/irvec"
}

opt_passes() {
  if [ -n "${FTLC_RUX_PASSES+x}" ]; then
    printf '%s\n' "$FTLC_RUX_PASSES" | tr ' ' '\n' | sed '/^$/d'
    return 0
  fi
  cat <<'EOF_PASSES'
ccfn-end_noreturn_blocks
ccfn-lower_builtin_calls
ccfn-fold_unreachable
ccfn-simplify_cfg
ccfn-order_blocks
ccir-mem2reg
ccfn-fold_ranged_checks
ccfn-fold_known_compares
ccfn-fold_constant_branches
ccfn-eliminate_dead_code
ccir-tailrec
ccfn-order_blocks
ccfn-expand_small_mem_copies
ccfn-scalarize_small_locals
ccfn-order_blocks
ccir-mem2reg
ccfn-simplify
ccfn-eliminate_dead_code
ccfn-order_blocks
ccfn-inline_calls
ccfn-order_blocks
ccir-mem2reg
ccfn-fold_known_compares
ccfn-fold_constant_branches
ccfn-eliminate_dead_code
ccfn-order_blocks
ccfn-return_boolean_calls
ccfn-combine_sincos
ccir-constants
ccfn-propagate_constant_arguments
ccfn-register_args
ccfn-return_in_registers
ccfn-expand_small_mem_copies
ccfn-sroa
ccfn-order_blocks
ccir-mem2reg
ccfn-eliminate_dead_code
ccfn-fold_unwritten_loads
ccfn-canonicalize_constants
ccfn-merge_narrow_stores
ccfn-load_through_alloca_phis
ccfn-switches_to_branches
ccfn-order_blocks
ccfn-thread_constant_branches
ccfn-float_phi_webs
ccfn-constant_local_tables
ccfn-order_blocks
ccfn-widen_sign_extensions
ccfn-widen_counted_extensions
ccfn-eliminate_dead_code
ccfn-propagate_loop_constants
ccfn-remove_empty_counted_loops
ccfn-fold_counting_loops
ccfn-fold_constant_branches
ccfn-simplify_cfg
ccfn-eliminate_dead_code
ccfn-propagate_equalities
ccfn-simplify
ccfn-local_value_numbering
ccfn-simplify
ccfn-eliminate_dead_code
ccfn-combine_byte_loads
ccfn-combine_byte_stores
ccfn-merge_loop_entries
ccfn-hoist_loop_invariants
ccfn-retire_narrow_counters
ccfn-local_value_numbering
ccfn-order_blocks
ccfn-promote_loop_loads
ccfn-order_blocks
ccfn-phi_join_reloads
ccfn-forward_stores_through_joins
ccfn-order_blocks
ccfn-widen_sign_extensions
ccfn-unswitch_loops
ccfn-fold_constant_branches
ccfn-simplify_cfg
ccfn-eliminate_dead_code
ccfn-fold_loop_bound_compares
ccfn-recognize_bit_loops
ccfn-simplify
ccfn-simplify_cfg
ccfn-eliminate_dead_code
ccfn-merge_equality_chains
ccfn-fold_branch_conditions
ccfn-fold_branch_conditions_one_bit
ccfn-order_blocks
ccfn-thread_decided_branches
ccir-jumpthread
ccfn-if_convert
ccfn-fold_branch_selects
ccfn-evaluate_constant_loops
ccfn-fold_constant_branches
ccfn-simplify_cfg
ccfn-eliminate_dead_code
ccfn-fold_dominated_branches
ccir-branches
ccfn-search_sorted_tables
ccfn-unroll_and_jam
ccfn-local_value_numbering
ccfn-simplify
ccfn-eliminate_dead_code
ccfn-reassociate_loop_chains
ccfn-count_up_loops
ccfn-eliminate_dead_code
ccfn-fill_loops_as_memset
ccfn-remove_empty_counted_loops
ccfn-vectorize_loops
ccfn-simplify
ccfn-fold_constant_branches
ccfn-eliminate_dead_code
ccfn-align_fill_loops
ccfn-simplify
ccfn-reciprocal_invariant_divisions
ccfn-simplify
ccfn-eliminate_dead_code
ccfn-order_blocks
ccfn-full_unroll
ccfn-unroll_loops
ccfn-simplify
ccfn-eliminate_dead_code
ccfn-eliminate_dead_stores
ccfn-drop_stores_of_loaded_values
ccfn-order_blocks
ccfn-reassociate_by_height
ccfn-slp
ccfn-split_combined_stores
ccfn-split_reloaded_copies
ccfn-reduce_counter_products
ccfn-rebase_latch_counters
ccfn-split_copy_words
ccir-extend
ccfn-fold_three_way_compares
ccfn-thread_phi_branches
ccfn-simplify_cfg
ccfn-split_branch_compares
ccfn-eliminate_dead_code
ccfn-split_branch_conjunctions
ccfn-sink_increments
ccfn-narrow_floats
ccfn-form_fp_abs
ccfn-eliminate_dead_code
ccfn-order_blocks
ccfn-form_value_tables
ccfn-simplify
ccfn-eliminate_dead_code
ccfn-duplicate_small_joins
ccfn-merge_select_diamonds
ccfn-branch_loaded_steps
ccfn-branch_recurrent_selects
ccfn-prefetch_tree_descents
ccfn-prefetch_search_probes
ccfn-order_blocks
ccfn-merge_constant_stores
ccfn-fold_fresh_local_loads
ccfn-order_blocks
ccfn-merge_constant_stores
ccfn-order_blocks
ccfn-merge_zero_stores
ccfn-merge_duplicate_phis
ccfn-fold_known_compares
ccfn-simplify
ccfn-fold_constant_branches
ccfn-simplify_cfg
ccfn-eliminate_dead_code
ccfn-reload_constant_loads
ccfn-eliminate_dead_code
ccfn-sink_into_arms
ccfn-drop_stores_of_loaded_values
ccfn-sink_single_uses
ccir-switch
ccfn-rebase_on_increment
ccfn-count_from_start
ccfn-disjoint_ors_as_adds
ccfn-widen_scaled_int_indexes
ccfn-divide_by_constants
ccfn-pair_divisions
EOF_PASSES
}

run_pp() {
  local src out rename a srcdir
  src=$1
  out=$2
  rename=$3
  case $src in
    */*) srcdir=${src%/*} ;;
    *) srcdir=. ;;
  esac
  set -- "-D_DEFAULT_SOURCE=1"
  while IFS= read -r a; do
    [ -n "$a" ] || continue
    set -- "$@" "$a"
  done < "$WORK/pp.opts"
  if [ "$rename" = 1 ]; then
    set -- "$@" "-Dmain=__rux_user_main"
  fi
  # pp asks for FTLC's intrinsic macros when an x86 header is named anywhere, even in a branch that is not taken
  "$BUILD/pp" --predef "$ROOT/rux/ccast/inc/predef-c.txt" --intrinsics "$ROOT/rux/ccast/inc/x86-macros.h" \
    -I "$srcdir" "$@" \
    -I "$ROOT/rux/ccast/inc" -I "$ROOT/rux/ccdriver/inc" \
    -I /usr/include/x86_64-linux-gnu -I /usr/include \
    "$src" > "$out"
}

UNIT_N=0
U=

# FTLC's drop_uncalled_functions: leave out the static functions that nothing
# reaches. `raw` works on unit.meta with raw.ir, `fin` on unit.fin.ir. A unit
# with a `used` or `alias` attribute keeps them all, and so does a refusal.
drop_uncalled() {
  local n
  if grep -qE '[^a-z_]used[^a-z_]|__used__|[^a-z]alias *\(|__alias__' "$U/unit.c"; then
    return 0
  fi
  if [ "$1" = raw ]; then
    n=$(wc -l < "$U/unit.meta") || return 2
    cat "$U/unit.meta" "$U/raw.ir" | "$BUILD/live" raw "$U/asm.s" > "$U/unit.live" || return 0
    head -n "$n" "$U/unit.live" > "$U/unit.meta" || return 2
    tail -n "+$((n + 1))" "$U/unit.live" > "$U/raw.ir" || return 2
  else
    "$BUILD/live" fin "$U/asm.s" < "$U/unit.fin.ir" > "$U/unit.live" || return 0
    mv "$U/unit.live" "$U/unit.fin.ir" || return 2
  fi
  return 0
}

compile_to_asm() {
  local src asm_out np st name CEMIT_FLAGS IR IRN tmp rc p tag
  src=$1
  asm_out=$2
  UNIT_N=$((UNIT_N + 1))
  if [ $# -ge 3 ]; then U=$3; else U="$WORK/u$UNIT_N"; fi
  mkdir -p "$U" || return 2

  case $src in
    *.c|*.S) run_pp "$src" "$U/unit.i" 1 || return $? ;;
    *.i) cp "$src" "$U/unit.i" || return 2 ;;
    *) echo "ftlc-rux.sh: cannot compile $src" >&2; return 2 ;;
  esac
  # a unit that uses __int128 gets the type and its operator functions ahead of its own text
  if grep -qwE '__int128|__int128_t|__uint128_t' "$U/unit.i"; then
    { cat "$ROOT/rux/ccdriver/rt/int128.h" && awk -f "$ROOT/rux/ccdriver/int128.awk" "$U/unit.i"; } > "$U/unit.w.i" || return 2
    mv "$U/unit.w.i" "$U/unit.i" || return 2
  fi
  # and one that uses _Complex gets its types ahead of everything and its functions after them
  if grep -qwE '_Complex|__complex__' "$U/unit.i"; then
    { cat "$ROOT/rux/ccdriver/rt/complex_types.h" "$ROOT/rux/ccdriver/rt/complex.h" &&
      awk -f "$ROOT/rux/ccdriver/complex.awk" "$U/unit.i"; } > "$U/unit.w.i" || return 2
    mv "$U/unit.w.i" "$U/unit.i" || return 2
  fi

  long_double=0
  # one that uses long double, by name or by a constant such as 1.5L, gets the struct that stands for it and the
  # functions its operators call; ccemit gives a unit its own copies of those it calls
  if grep -qwE 'long[[:space:]]+double|double[[:space:]]+long' "$U/unit.i" ||
     grep -qE '(^|[^A-Za-z0-9_])([0-9]+\.[0-9]*|\.[0-9]+|[0-9]+[eE][-+]?[0-9]+)([eE][-+]?[0-9]+)?[lL]([^A-Za-z0-9_]|$)' "$U/unit.i"; then
    cat "$ROOT/rux/ccast/inc/ldouble.h" "$U/unit.i" > "$U/unit.w.i" || return 2
    mv "$U/unit.w.i" "$U/unit.i" || return 2
    long_double=1
  fi

  "$BUILD/minify" < "$U/unit.i" > "$U/unit.c" 2> "$U/ctors" || { cat "$U/ctors" >&2; return 2; }
  : > "$U/weak"
  if [ -s "$U/ctors" ]; then add_ctors "$src" "$U/ctors" "$U/unit.c" "$U/weak"; fi
  # the back end types the arguments of printf only: fprintf and the others that print a long double are called
  # through a pointer of their format's types
  if [ "$long_double" -eq 1 ]; then
    "$BUILD/pf" -casts < "$U/unit.c" > "$U/unit.w.c" || return 2
    mv "$U/unit.w.c" "$U/unit.c" || return 2
  fi
  # meta also writes the functions of the unit's inline assembly on standard error
  "$BUILD/meta" "$U/synth.c" < "$U/unit.c" > "$U/unit.meta" 2> "$U/asm.s" || {
    rc=$?
    awk -v input="$src" -f "$ROOT/rux/ccdriver/diagnose.awk" "$U/asm.s" "$U/unit.i" >&2 || cat "$U/asm.s" >&2
    return "$rc"
  }
  "$BUILD/pf" "$U/synth.c" < "$U/unit.c" | "$BUILD/lower" > "$U/raw.ir" || return $?
  # a weak name this unit does not define may have the address 0, and the passes take the address of a function or
  # a global for non-zero: such a unit is not optimised
  local weak_undef=0
  while read -r name; do
    grep -qE "^func $name\(" "$U/raw.ir" || grep -qE "name=$name .*undef=0" "$U/unit.meta" || weak_undef=1
  done < "$U/weak"
  # a call of a weak function must not be bound to this unit's body: the optimizer sees an unknown function
  while read -r name; do
    sed -i -E "s/Call @$name( |\$)/Call @__rux_weakref_$name\1/g" "$U/raw.ir"
  done < "$U/weak"
  # FTLC's fold_constant_conditions. At every level: the passes below leave some
  # constant switches with negative cases, and one of them folds a 64-bit one wrongly
  if "$BUILD/condfold" < "$U/raw.ir" > "$U/folded.ir"; then mv "$U/folded.ir" "$U/raw.ir" || return 2; fi
  # FTLC's infer_noreturn, on optimized code only: nothing runs after a call that never returns, so a function
  # used only there is dropped below, defined or not
  if [ "$OPT_LEVEL" -gt 0 ] && "$BUILD/noreturn" < "$U/raw.ir" > "$U/ended.ir"; then
    mv "$U/ended.ir" "$U/raw.ir" || return 2
  fi
  drop_uncalled raw || return $?
  # FTLC runs merge_zero_fills and fold_double_negations on unoptimized code only
  if [ "$OPT_LEVEL" -eq 0 ]; then
    if "$BUILD/zerofill" < "$U/raw.ir" > "$U/filled.ir"; then mv "$U/filled.ir" "$U/raw.ir" || return 2; fi
    if "$BUILD/negfold" < "$U/raw.ir" > "$U/negated.ir"; then mv "$U/negated.ir" "$U/raw.ir" || return 2; fi
  fi
  # FTLC's instrument_profile, ahead of the optimizer
  if [ "$PROFGEN" -eq 1 ]; then
    rc=0
    cat "$U/unit.meta" "$U/raw.ir" | "$BUILD/profgen" "$PROFPATH" > "$U/counted.ir" 2> "$U/newmeta" || rc=$?
    # status 1: a unit with no functions of its own
    if [ "$rc" -eq 0 ]; then
      mv "$U/counted.ir" "$U/raw.ir" || return 2
      cat "$U/newmeta" >> "$U/unit.meta" || return 2
    elif [ "$rc" -ne 1 ]; then
      cat "$U/newmeta" >&2
      return 2
    fi
  fi
  # the optimisation passes' per-instruction tables are sized for smaller units than irlib now reads: a unit this
  # large is compiled as at -O0, and its registers are still allocated (the code is a third the size, and ccasm
  # reads at most 16M of it)
  local unit_opt=$OPT_LEVEL big=0
  if [ "$weak_undef" -eq 1 ] || [ "$(wc -l < "$U/raw.ir")" -gt 100000 ]; then
    big=1
    unit_opt=0
  fi
  unreach=0; alloca=0; hasor=0; byteload=0; hassext=0; haszext=0
  hasphi=0; smallstore=0; hassar=0; selfcall=0; hasconst=0
  if [ "$unit_opt" -ge 1 ]; then
    "$BUILD/irprep" < "$U/raw.ir" > "$U/unit.ir" 2> "$U/irflags" || return 2
    cp "$U/unit.ir" "$U/unit.orig.ir" || return 2
    IR="$U/unit.ir"
    read -r flagline < "$U/irflags" || flagline=
    set -- $flagline
    while [ $# -ge 2 ]; do
      case $1 in
        unreach) unreach=$2 ;;
        alloca) alloca=$2 ;;
        or) hasor=$2 ;;
        byteload) byteload=$2 ;;
        sext) hassext=$2 ;;
        zext) haszext=$2 ;;
        phi) hasphi=$2 ;;
        smallstore) smallstore=$2 ;;
        sar) hassar=$2 ;;
        selfcall) selfcall=$2 ;;
        const) hasconst=$2 ;;
      esac
      shift 2
    done
  else
    IR="$U/raw.ir"
  fi
  IRN="$U/unit.next.ir"

  if [ "$unit_opt" -ge 1 ]; then
    vector=0
    while read -r p tag; do
      [ -n "$p" ] || continue
      run=1
      case $p in
        ccir-mem2reg)
          if [ "$alloca" -eq 0 ]; then run=0; fi ;;
        ccfn-widen_counted_extensions)
          if [ "$hasphi" -eq 0 ] || { [ "$hassext" -eq 0 ] && [ "$haszext" -eq 0 ]; }; then run=0; fi ;;
        ccfn-combine_byte_loads)
          if [ "$hasor" -eq 0 ] || [ "$byteload" -eq 0 ]; then run=0; fi ;;
        ccfn-combine_byte_stores|ccfn-eliminate_dead_stores)
          if [ "$hasconst" -eq 0 ] || [ "$smallstore" -eq 0 ]; then run=0; fi ;;
        ccfn-widen_sign_extensions)
          if [ "$hassext" -eq 0 ] || { [ "$hasphi" -eq 0 ] && [ "$hassar" -eq 0 ]; }; then run=0; fi ;;
        ccir-tailrec)
          if [ "$selfcall" -eq 0 ]; then run=0; fi ;;
      esac
      [ "$run" -eq 1 ] || continue
      [ -x "$BUILD/p_$p" ] || build_pass "$p" || return $?
      rc=0
      if [ "$p" = ccfn-constant_local_tables ] || [ "$p" = ccfn-slp ] || [ "$p" = ccfn-form_value_tables ]; then
        # the new constants it makes come on stderr as metadata lines
        cat "$U/unit.meta" "$IR" | "$BUILD/p_$p" > "$IRN" 2> "$U/newglobs" || rc=$?
        if [ "$rc" -eq 0 ]; then cat "$U/newglobs" >> "$U/unit.meta"; fi
      elif [ "$p" = ccfn-hoist_loop_invariants ]; then
        # the driver has no alias or callee facts: say so, and the pass moves only what needs none
        { cat "$U/unit.meta"; printf '; facts none\n'; cat "$IR"; } | "$BUILD/p_$p" > "$IRN" || rc=$?
      elif [ "$tag" = full ]; then
        cat "$U/unit.meta" "$IR" | "$BUILD/p_$p" > "$IRN" || rc=$?
      else
        "$BUILD/p_$p" < "$IR" > "$IRN" || rc=$?
      fi
      # a pass with its own printer drops what the code generator needs to know of vector instructions
      if [ "$rc" -eq 0 ] && [ "$vector" -eq 1 ]; then
        awk -f "$ROOT/rux/ccdriver/keep-vector-notes.awk" "$IR" "$IRN" > "$IRN.v" && mv "$IRN.v" "$IRN" || rc=$?
      fi
      # a pass that refuses its input is skipped; FTLC_RUX_TRACE=1 names it
      if [ "$rc" -ne 0 ] && [ -n "${FTLC_RUX_TRACE:-}" ]; then
        echo "ftlc-rux: pass $p skipped ($rc)" >&2
      fi
      if [ "$rc" -eq 0 ]; then
        tmp=$IR
        IR=$IRN
        IRN=$tmp
        if [ "$p" = ccir-mem2reg ]; then hasphi=1; fi
        case $p in
          ccfn-slp|ccfn-vectorize*) vector=1 ;;
        esac
      fi
    done < "$WORK/passes"
  fi

  if [ "$unit_opt" -ge 1 ]; then
    if "$BUILD/inline" < "$IR" > "$IRN"; then
      tmp=$IR
      IR=$IRN
      IRN=$tmp
    fi
  fi

  CEMIT_FLAGS=
  if [ "$unit_opt" -ge 1 ] || [ "$big" -eq 1 ]; then
    CEMIT_FLAGS=--regalloc
  fi
  : > "$U/unit.ftypes" || return 2
  "$BUILD/irfin" "$U/unit.meta" "$U/unit.ftypes" < "$IR" > "$U/unit.fin.ir" || return $?
  if [ "$OPT_LEVEL" -ge 1 ]; then drop_uncalled fin || return $?; fi
  if ! "$BUILD/ccemit" $CEMIT_FLAGS < "$U/unit.fin.ir" > "$asm_out" 2>/dev/null; then
    # the fallback hides a broken pass: FTLC_RUX_STRICT=1 makes it an error
    if [ -n "${FTLC_RUX_STRICT:-}" ]; then
      echo "ftlc-rux: ccemit refused the optimized IR" >&2
      return 1
    fi
    if [ "$unit_opt" -ge 1 ] && ! cmp -s "$IR" "$U/unit.orig.ir"; then
      : > "$U/unit.ftypes" || return 2
      "$BUILD/irfin" "$U/unit.meta" "$U/unit.ftypes" < "$U/unit.orig.ir" > "$U/unit.fin.ir" || return $?
      drop_uncalled fin || return $?
      "$BUILD/ccemit" $CEMIT_FLAGS < "$U/unit.fin.ir" > "$asm_out" || return $?
    else
      "$BUILD/ccemit" $CEMIT_FLAGS < "$U/unit.fin.ir" > "$asm_out" || return $?
    fi
  fi
  if [ -s "$U/unit.ftypes" ]; then
    while IFS= read -r l; do
      printf '%s\n' "$l"
    done < "$U/unit.ftypes" >> "$asm_out" || return 2
  fi
  if [ -s "$U/asm.s" ]; then
    sed -n '/^# rux-asm/,$p' "$U/asm.s" >> "$asm_out" || return 2
  fi
  if [ -s "$U/weak" ]; then
    sed -i 's/__rux_weakref_//g' "$asm_out" || return 2
    while read -r name; do echo ".weak $name"; done < "$U/weak" >> "$asm_out" || return 2
  fi
  return 0
}

assemble_to_obj() {
  local src obj
  src=$1
  obj=$2
  if [ "$ASLD" = 1 ]; then
    as -o "$obj" "$src" || return $?
  else
    "$BUILD/ccasm" < "$src" > "$obj" || return $?
  fi
}

# add_ctors SOURCE NAMES UNIT: a global function __rux_ctor_<hash>_<i> per constructor or destructor of the unit, which
# the linked program calls before main (a destructor registers itself with atexit there)
add_ctors() {
  local h i kind name
  h=$(printf '%s' "$1" | cksum | cut -d' ' -f1)
  i=0
  if grep -q '^[cd] ' "$2"; then echo "int atexit(void (*)(void));" >> "$3"; fi
  while read -r kind name; do
    i=$((i + 1))
    case $kind in
      c) echo "void __rux_ctor_${h}_$i(void) { $name(); }" >> "$3" ;;
      d) echo "void __rux_ctor_${h}_$i(void) { atexit($name); }" >> "$3" ;;
      w) echo "$name" >> "$4" ;;
    esac
  done < "$2"
}

# when some object has constructors, a start file that calls them before main replaces the plain one
ensure_ctor_start() {
  local names n
  names=$(tr '\n' '\0' < "$WORK/objects" | xargs -0 -r grep -haoE '__rux_ctor_[0-9]+_[0-9]+' | sort -u)
  [ -n "$names" ] || return 0
  {
    echo '  pushq %rdi'
    echo '  pushq %rsi'
    echo '  pushq %rdx'
    echo '  pushq %rdx'
    for n in $names; do echo "  call $n"; done
    echo '  popq %rdx'
    echo '  popq %rdx'
    echo '  popq %rsi'
    echo '  popq %rdi'
  } > "$WORK/ctorcalls.s"
  awk -v f="$WORK/ctorcalls.s" '$0 == "  call main" { while ((getline l < f) > 0) print l } { print }' \
    "$ROOT/rux/ccemit/start.s" > "$WORK/start.s"
  START_OBJ="$WORK/start.o"
  if [ "$ASLD" = 1 ]; then
    as -o "$START_OBJ" "$WORK/start.s" || exit 2
  else
    "$BUILD/ccasm" < "$WORK/start.s" > "$START_OBJ" || exit 2
  fi
}

ensure_start() {
  local tmp
  if [ "$ASLD" = 1 ]; then
    START_OBJ="$BUILD/start.as.o"
  else
    START_OBJ="$BUILD/start.o"
  fi
  if [ ! -f "$START_OBJ" ] || [ "$ROOT/rux/ccemit/start.s" -nt "$START_OBJ" ]; then
    tmp="$START_OBJ.tmp.$$"
    if [ "$ASLD" = 1 ]; then
      if ! as -o "$tmp" "$ROOT/rux/ccemit/start.s"; then
        rm -f "$tmp"
        exit 2
      fi
    else
      if ! "$BUILD/ccasm" < "$ROOT/rux/ccemit/start.s" > "$tmp"; then
        rm -f "$tmp"
        exit 2
      fi
    fi
    mv "$tmp" "$START_OBJ" || exit 2
  fi
}

ARC_N=0
add_archive() {
  local lib m obj list
  lib=$1
  list=$(ar t "$lib" 2>/dev/null) || {
    echo "ftlc-rux.sh: cannot read archive $lib" >&2
    exit 2
  }
  for m in $list; do
    [ -n "$m" ] || continue
    ARC_N=$((ARC_N + 1))
    obj="$WORK/arc-$ARC_N.o"
    if ! ar p "$lib" "$m" > "$obj"; then
      echo "ftlc-rux.sh: cannot extract $m from $lib" >&2
      exit 2
    fi
    printf '%s\n' "$obj" >> "$WORK/objects"
  done
}

OUT_OPEN=
if [ "$MODE" = "pre" ] && [ -z "$OUT" ]; then
  OUT_OPEN=1
fi

case $MODE in
  pre)
    ensure_pp
    while IFS= read -r src; do
      [ -n "$src" ] || continue
      case $src in
        *.c|*.S)
          if [ -n "$OUT_OPEN" ]; then
            run_pp "$src" "$WORK/pre.i" 0 || exit $?
            cat "$WORK/pre.i" || exit 2
          else
            run_pp "$src" "$OUT" 0 || exit $?
          fi
          ;;
        *)
          if [ -n "$OUT_OPEN" ]; then
            cat "$src" || exit 2
          else
            cp "$src" "$OUT" || exit 2
          fi
          ;;
      esac
    done < "$WORK/inputs"
    exit 0
    ;;
  asm)
    ensure_compiler
    n=0
    while IFS= read -r src; do
      [ -n "$src" ] || continue
      n=$((n + 1))
      base=${src##*/}
      stem=${base%.*}
      if [ -n "$OUT" ]; then dst=$OUT; else dst="$stem.s"; fi
      case $src in
        *.c|*.S)
          ( compile_to_asm "$src" "$dst" "$WORK/u$n" ) < /dev/null &
          queue_job "$!"
          ;;
        *)
          ( cp "$src" "$dst" ) < /dev/null &
          queue_job "$!"
          ;;
      esac
    done < "$WORK/inputs"
    wait_jobs
    exit 0
    ;;
  compile)
    ensure_compiler
    n=0
    while IFS= read -r src; do
      [ -n "$src" ] || continue
      n=$((n + 1))
      base=${src##*/}
      stem=${base%.*}
      if [ -n "$OUT" ]; then dst=$OUT; else dst="$stem.o"; fi
      case $src in
        *.c|*.S)
          ( compile_to_asm "$src" "$WORK/asm-$n.s" "$WORK/u$n" &&
            assemble_to_obj "$WORK/asm-$n.s" "$dst" ) < /dev/null &
          queue_job "$!"
          ;;
        *.s)
          ( assemble_to_obj "$src" "$dst" ) < /dev/null &
          queue_job "$!"
          ;;
        *.o|*.a)
          if [ "$src" != "$dst" ]; then
            ( cp "$src" "$dst" ) < /dev/null &
            queue_job "$!"
          fi
          ;;
        *)
          echo "ftlc-rux.sh: cannot compile $src" >&2
          exit 2
          ;;
      esac
    done < "$WORK/inputs"
    wait_jobs
    exit 0
    ;;
esac

# link mode
if [ -z "$OUT" ]; then
  OUT=a.out
fi
if [ "$PROFGEN" -eq 1 ] && [ -z "$PROFPATH" ]; then
  PROFPATH=$OUT.ftlprof
  case $PROFPATH in /*) ;; *) PROFPATH=$PWD/$PROFPATH ;; esac
fi
: > "$WORK/objects"
ensure_compiler
n=0
while IFS= read -r src; do
  [ -n "$src" ] || continue
  n=$((n + 1))
  case $src in
    *.c|*.S)
      obj="$WORK/link-$n.o"
      printf '%s\n' "$obj" >> "$WORK/objects"
      ( compile_to_asm "$src" "$WORK/link-$n.s" "$WORK/u$n" &&
        assemble_to_obj "$WORK/link-$n.s" "$obj" ) < /dev/null &
      queue_job "$!"
      ;;
    *.s)
      obj="$WORK/link-$n.o"
      printf '%s\n' "$obj" >> "$WORK/objects"
      ( assemble_to_obj "$src" "$obj" ) < /dev/null &
      queue_job "$!"
      ;;
    *.a)
      add_archive "$src"
      ;;
    *.o)
      printf '%s\n' "$src" >> "$WORK/objects"
      ;;
    *.bin)
      # raw data, which ccelf names after the file
      if [ "$ASLD" = 1 ]; then
        echo "ftlc-rux.sh: $src needs ccelf" >&2
        exit 2
      fi
      printf '%s\n' "$src" >> "$WORK/objects"
      ;;
    *)
      echo "ftlc-rux.sh: cannot link $src" >&2
      exit 2
      ;;
  esac
done < "$WORK/inputs"
wait_jobs

ensure_start

# the runtime of _Thread_local objects, linked only when an object uses it
while IFS= read -r a; do
  [ -n "$a" ] || continue
  if grep -q __rux_tls_addr "$a" 2>/dev/null; then
    if [ ! -f "$BUILD/rt_tls.o" ] || [ "$ROOT/rux/ccdriver/rt/tls.c" -nt "$BUILD/rt_tls.o" ]; then
      FTLC_RUX_BUILD="$BUILD" RUL_LANG="$RUL_LANG" sh "$ROOT/rux/ccdriver/ftlc-rux.sh" \
        -c -O2 "$ROOT/rux/ccdriver/rt/tls.c" -o "$BUILD/rt_tls.tmp.$$.o" || exit 2
      mv "$BUILD/rt_tls.tmp.$$.o" "$BUILD/rt_tls.o" || exit 2
    fi
    printf '%s\n' "$BUILD/rt_tls.o" >> "$WORK/objects"
    break
  fi
done < "$WORK/objects"

# and the runtime of -fprofile-generate, when an object has counters
while IFS= read -r a; do
  [ -n "$a" ] || continue
  if grep -q __rux_prof_enter "$a" 2>/dev/null; then
    if [ ! -f "$BUILD/rt_profile.o" ] || [ "$ROOT/rux/ccdriver/rt/profile.c" -nt "$BUILD/rt_profile.o" ]; then
      FTLC_RUX_BUILD="$BUILD" RUL_LANG="$RUL_LANG" sh "$ROOT/rux/ccdriver/ftlc-rux.sh" \
        -c -O2 "$ROOT/rux/ccdriver/rt/profile.c" -o "$BUILD/rt_profile.tmp.$$.o" || exit 2
      mv "$BUILD/rt_profile.tmp.$$.o" "$BUILD/rt_profile.o" || exit 2
    fi
    printf '%s\n' "$BUILD/rt_profile.o" >> "$WORK/objects"
    break
  fi
done < "$WORK/objects"

ensure_ctor_start
set -- "$START_OBJ"
while IFS= read -r a; do
  [ -n "$a" ] || continue
  set -- "$@" "$a"
done < "$WORK/objects"
while IFS= read -r a; do
  [ -n "$a" ] || continue
  set -- "$@" "$a"
done < "$WORK/libdirs"
while IFS= read -r a; do
  [ -n "$a" ] || continue
  case $a in
    -lc|-lm)
      set -- "$@" "$a"
      ;;
    -lpthread|-ldl|-lrt)
      # part of libc since glibc 2.34
      ;;
    -l*)
      lname=${a#-l}
      found=
      while IFS= read -r ld; do
        [ -n "$ld" ] || continue
        ldir=${ld#-L}
        if [ -f "$ldir/lib$lname.a" ]; then
          add_archive "$ldir/lib$lname.a"
          found=1
          break
        fi
      done < "$WORK/libdirs"
      if [ -z "$found" ]; then
        set -- "$@" "$a"
      fi
      ;;
    *)
      set -- "$@" "$a"
      ;;
  esac
done < "$WORK/libs"
# archives from -l were appended to objects; add them now
while IFS= read -r a; do
  [ -n "$a" ] || continue
  case $a in
    "$WORK"/arc-*.o)
      case " $* " in
        *" $a "*) ;;
        *) set -- "$@" "$a" ;;
      esac
      ;;
  esac
done < "$WORK/objects"
set -- "$@" -lc -lm

if [ "$ASLD" = 1 ]; then
  ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$OUT" "$@" || exit $?
else
  "$BUILD/ccelf" -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$OUT" "$@" || exit $?
fi
exit 0
