#!/bin/sh
# usage: cmp-any.sh PASS PORT_BINARY FILE...  (FULL=1 feeds the port the full format, like cmp.sh; used by check.sh for .cpp tests)
# usage: cmp-any.sh PASS PORT_BINARY FILE...   (FULL=1 feeds the port the full format, like cmp.sh)
S=/home/nhanjs/projects/ftlc-oc/_run; R=$S/irpass-ref; pass=$1; bin=$2; shift 2
same=0; diff=0; unsup=0; changed=0; samech=0; skip=0; renum=0
T=$(mktemp -d "${TMPDIR:-/tmp}/cmpany.XXXXXX") || exit 1; trap 'rm -rf "$T"' EXIT
for f in "$@"; do
  FTLC_NOCACHE=1 timeout 60 $R $pass $f --before >$T/b 2>/dev/null && FTLC_NOCACHE=1 timeout 60 $R $pass $f --after >$T/a 2>/dev/null || { skip=$((skip+1)); continue; }
  sed -i '/^===== /d' $T/a $T/b
  if [ -n "$FULL" ]; then IRREF_FULL=1 FTLC_NOCACHE=1 timeout 60 $R $pass $f --before 2>/dev/null | sed "/^===== /d" >$T/in; else cp $T/b $T/in; fi
  c=0; cmp -s $T/b $T/a || { c=1; changed=$((changed+1)); }
  timeout 30 $bin < $T/in > $T/o 2>/dev/null; rc=$?
  if [ $rc = 3 ]; then unsup=$((unsup+1)); echo "UNSUP $f"; elif [ $rc = 0 ] && cmp -s $T/o $T/a; then same=$((same+1)); samech=$((samech+c)); elif [ $rc = 0 ] && [ "$(awk -f $S/renum.awk $T/o)" = "$(awk -f $S/renum.awk $T/a)" ]; then same=$((same+1)); samech=$((samech+c)); renum=$((renum+1)); else diff=$((diff+1)); echo "DIFF rc=$rc $f"; fi
done
echo "$pass: same=$same (of which FTLC changed the IR: $samech of $changed) diff=$diff unsupported=$unsup ref_skipped=$skip same_after_renumbering=$renum"
