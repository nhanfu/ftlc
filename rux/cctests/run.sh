#!/bin/sh
# run.sh: C programs of rux/cctests through the Rux pipeline (rux/ccdriver/ftlc-rux.sh) against FTLC.
#
#   FTLC=/path/to/ftlc RUL_LANG=/path/to/rul-lang TMPDIR=/path/to/private/dir sh rux/cctests/run.sh [NAME...]
#
# Every progs/*.c and reduced/*.c (or the NAMEs given, with or without .c) is built by FTLC (-O0, FTLC_NOCACHE=1) and
# by ftlc-rux.sh at -O0 and -O1. The stdout and the exit status of each build must equal those of the FTLC build.
# A failure is listed in BUGS.md as a section "## NAME" with a line "Opts: -O0", "Opts: -O1" or "Opts: -O0 -O1" (the
# options that fail) and the stage at fault. run.sh exits 0 when every failure is a listed one (for those options),
# and 1 otherwise. A listed bug that now passes is reported as FIXED and does not change the status.
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
: "${FTLC:?set FTLC to the FTLC binary (stage2)}"
export RUL_LANG=${RUL_LANG:-/home/nhanjs/projects/rul-wt/ruxc-fast}
export TMPDIR=${TMPDIR:-/tmp}
scratch=$(mktemp -d "$TMPDIR/cctests.XXXXXX") || exit 2
trap 'rm -rf "$scratch"' EXIT
rux_driver="$root/rux/ccdriver/ftlc-rux.sh"
bugs="$here/BUGS.md"

# the list of programs: the arguments, or all of them
if [ $# -gt 0 ]; then
  list=""
  for n in "$@"; do
    n=$(basename "$n" .c)
    f=$(ls "$here"/progs/"$n".c "$here"/reduced/"$n".c 2>/dev/null | head -1)
    [ -n "$f" ] || { echo "no program $n" >&2; exit 2; }
    list="$list $f"
  done
else
  list=$(ls "$here"/progs/*.c "$here"/reduced/*.c 2>/dev/null)
fi

# listed: does BUGS.md list NAME for option OPT?
listed() {  # listed NAME OPT
  awk -v n="$1" -v o="$2" '
    /^## / { cur = $2; next }
    /^Opts:/ && cur == n { for (i = 2; i <= NF; i++) if ($i == o) found = 1 }
    END { exit !found }' "$bugs"
}

ok=0; bad=0; listed_n=0; fixed=0
for src in $list; do
  name=$(basename "$src" .c)
  w="$scratch/$name"
  mkdir -p "$w"
  if ! FTLC_NOCACHE=1 "$FTLC" -O0 -o "$w/ref" "$src" > "$w/ref.log" 2>&1; then
    echo "REFERENCE-FAIL $name (FTLC could not build it)"
    bad=$((bad + 1))
    continue
  fi
  timeout 20 "$w/ref" > "$w/ref.out" 2>/dev/null; rst=$?
  for opt in -O0 -O1; do
    reason=""
    timeout 900 "$rux_driver" "$opt" -o "$w/rux$opt" "$src" > "$w/build$opt.log" 2>&1; bst=$?
    if [ "$bst" -ne 0 ]; then
      reason="build failed (status $bst)"
    else
      timeout 20 "$w/rux$opt" > "$w/out$opt" 2>/dev/null; st=$?
      if [ "$st" -ne "$rst" ]; then
        reason="exit status $st, FTLC $rst"
      elif ! cmp -s "$w/out$opt" "$w/ref.out"; then
        reason="stdout differs"
      fi
    fi
    if [ -z "$reason" ]; then
      if listed "$name" "$opt"; then
        echo "FIXED $name $opt (listed in BUGS.md, now passes)"
        fixed=$((fixed + 1))
      fi
      ok=$((ok + 1))
    elif listed "$name" "$opt"; then
      echo "LISTED $name $opt: $reason"
      listed_n=$((listed_n + 1))
    else
      echo "FAIL $name $opt: $reason"
      bad=$((bad + 1))
    fi
  done
done
echo "cctests: $ok passing builds, $listed_n listed bugs failing, $fixed fixed, $bad unlisted failures"
[ "$bad" -eq 0 ]
