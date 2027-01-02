#!/bin/sh
# rux/irlib/check.sh: irprint.rux (the module irlib.ir) reads the full IR format (IRREF_FULL=1 from irpass-ref) and prints the plain format.
# For every .c in rux/ccir/tests and rux/ccir-ref/tests, and for the passes lvn and eliminate_dead_code:
#   IRREF_FULL=1 irpass-ref PASS FILE.c --before | irprint   must equal   irpass-ref PASS FILE.c --before   byte for byte.
# The plain text is also read back by irprint unchanged (a second, smaller check per file).
# irlib.cfg (cfgdump.rux) must compute FTLC's rpo, idom, dom and loop_depth keys, and irlib.edit (editcheck.rux) must
# leave the plain text unchanged after splitting every edge and undoing it.
# usage: check.sh [IRPASS_REF_BINARY]   (or set IRPASS_REF; RUXC is the ruxc to build with)
# Scratch files go to $TMPDIR (set it to a private directory).
here=$(cd "$(dirname "$0")" && pwd)
bin=${IRPASS_REF:-${1:-$here/../../../_run/irpass-ref}}
ruxc=${RUXC:-/home/nhanjs/projects/rul-wt/develop-merge/rux/build/ruxc}
scratch=${TMPDIR:-/tmp}/irprint-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
[ -x "$bin" ] || { echo "FAIL no executable: $bin"; exit 1; }
timeout 900 "$ruxc" --lib="$here/.." "$here/irprint.rux" "$scratch/irprint" > "$scratch/build.log" 2>&1 || { echo "FAIL build rux/irlib/irprint.rux"; cat "$scratch/build.log"; exit 1; }
for t in cfgdump editcheck constprint aliasdump; do
  timeout 900 "$ruxc" --lib="$here/.." "$here/$t.rux" "$scratch/$t" > "$scratch/build.log" 2>&1 || { echo "FAIL build rux/irlib/$t.rux"; cat "$scratch/build.log"; exit 1; }
done
# FTLC's analysis keys of the full format as cfgdump prints them; dom is printed only when FTLC numbered the tree
want_cfg='/^func / { fi++; k=0; next }
/^b[0-9]+:/ { r=-1; idm=-1; pre=-1; post=-1; d=0
  for (i=2;i<=NF;i++) { split($i,a,"="); if (a[1]=="rpo") r=a[2]; if (a[1]=="idom") { idm=a[2]; sub(/^b/,"",idm) }
    if (a[1]=="dom") { split(a[2],q,"-"); pre=q[1]; post=q[2] } if (a[1]=="loop_depth") d=a[2] }
  print fi-1, k, r, idm, pre, post, d; k++ }'
con_same=0; con_diff=0; cfg_same=0; cfg_diff=0; edit_same=0; edit_diff=0
same=0; diff=0; refbad=0; plain_same=0; plain_diff=0
for dir in "$here/../ccir/tests" "$here/../ccir-ref/tests" "$here/../ccfull/tests" "$here/tests"; do
  for src in "$dir"/*.c; do
    [ -f "$src" ] || continue
    for p in lvn eliminate_dead_code; do
      name="$(basename "$(dirname "$dir")")/$(basename "$src") $p"
      if ! FTLC_NOCACHE=1 timeout 120 "$bin" "$p" "$src" --before > "$scratch/plain" 2>"$scratch/err"; then
        refbad=$((refbad + 1)); echo "REF FAIL $name"; continue
      fi
      if ! IRREF_FULL=1 FTLC_NOCACHE=1 timeout 120 "$bin" "$p" "$src" --before > "$scratch/full" 2>"$scratch/err"; then
        refbad=$((refbad + 1)); echo "REF FAIL (full) $name"; continue
      fi
      if ! grep -q '^; irref-full 1$' "$scratch/full"; then
        diff=$((diff + 1)); echo "FAIL no full header $name"; continue
      fi
      timeout 60 "$scratch/irprint" < "$scratch/full" > "$scratch/out" 2>"$scratch/err"
      rc=$?
      if [ "$rc" -eq 0 ] && cmp -s "$scratch/out" "$scratch/plain"; then
        same=$((same + 1))
      else
        diff=$((diff + 1)); echo "FAIL full $name (status $rc)"
      fi
      # the full format without module lines and key groups
      sed -e '/^;/d' -e 's/  ; [a-z_]*=.*$//' "$scratch/full" > "$scratch/want"
      timeout 60 "$scratch/constprint" < "$scratch/full" > "$scratch/out" 2>"$scratch/err"
      if cmp -s "$scratch/out" "$scratch/want"; then con_same=$((con_same + 1)); else con_diff=$((con_diff + 1)); echo "FAIL consts $name"; fi
      awk "$want_cfg" "$scratch/full" > "$scratch/want"
      timeout 60 "$scratch/cfgdump" < "$scratch/full" 2>"$scratch/err" \
        | awk 'NR==FNR { if ($5==-1) nodom[$1" "$2]=1; next } { if (nodom[$1" "$2]) { $5=-1; $6=-1 } print }' "$scratch/want" - > "$scratch/got"
      if cmp -s "$scratch/want" "$scratch/got"; then cfg_same=$((cfg_same + 1)); else cfg_diff=$((cfg_diff + 1)); echo "FAIL cfg $name"; fi
      timeout 60 "$scratch/editcheck" < "$scratch/full" > "$scratch/out" 2>"$scratch/err"
      rc=$?
      if [ "$rc" -eq 0 ] && cmp -s "$scratch/out" "$scratch/plain"; then edit_same=$((edit_same + 1)); else edit_diff=$((edit_diff + 1)); echo "FAIL edit $name (status $rc)"; fi
      timeout 60 "$scratch/irprint" < "$scratch/plain" > "$scratch/out" 2>"$scratch/err"
      rc=$?
      if [ "$rc" -eq 0 ] && cmp -s "$scratch/out" "$scratch/plain"; then
        plain_same=$((plain_same + 1))
      else
        plain_diff=$((plain_diff + 1)); echo "FAIL plain $name (status $rc)"
      fi
    done
  done
done
# irlib.alias (aliasdump): the facts of two stages of tests/alias_facts.c, checked by hand (see README.md, irlib.alias)
alias_bad=0
IRREF_FULL=1 FTLC_NOCACHE=1 timeout 120 "$bin" lvn "$here/tests/alias_facts.c" --before > "$scratch/af1" 2>"$scratch/err" && timeout 60 "$scratch/aliasdump" < "$scratch/af1" > "$scratch/af1.out" 2>"$scratch/err" && cmp -s "$scratch/af1.out" "$here/tests/alias_facts.lvn.facts" || { alias_bad=$((alias_bad + 1)); echo "FAIL alias facts lvn"; }
IRREF_FULL=1 FTLC_NOCACHE=1 timeout 120 "$bin" fold_unwritten_globals "$here/tests/alias_facts.c" --after > "$scratch/af2" 2>"$scratch/err" && timeout 60 "$scratch/aliasdump" < "$scratch/af2" > "$scratch/af2.out" 2>"$scratch/err" && cmp -s "$scratch/af2.out" "$here/tests/alias_facts.fold.facts" || { alias_bad=$((alias_bad + 1)); echo "FAIL alias facts fold"; }
# the reader numbers blocks by position when the labels leave numbers out
gap_bad=0
timeout 60 "$scratch/irprint" < "$here/tests/label_gaps.ir" > "$scratch/out" 2>"$scratch/err" && cmp -s "$scratch/out" "$here/tests/label_gaps.want" || { gap_bad=1; echo "FAIL label gaps"; }
echo "irprint: $same same, $diff different, $refbad reference failures (plain input: $plain_same same, $plain_diff different)"
echo "consts: $con_same same, $con_diff different"
echo "cfg: $cfg_same same, $cfg_diff different; edit round trips: $edit_same same, $edit_diff different"
echo "alias facts: $((2 - alias_bad)) of 2 same"
[ "$diff" -eq 0 ] && [ "$refbad" -eq 0 ] && [ "$plain_diff" -eq 0 ] && [ "$cfg_diff" -eq 0 ] && [ "$edit_diff" -eq 0 ] && [ "$con_diff" -eq 0 ] && [ "$alias_bad" -eq 0 ] && [ "$gap_bad" -eq 0 ]
