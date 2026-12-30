#!/bin/sh
# check.sh FTLC PP FILE...: run FTLC -E and the port PP on each FILE and compare stdout byte for byte.
# Each file is run from its own directory under its base name, so the #line markers match. The predefined macros
# come from FTLC -dM on an empty file (as rux/pp/check.sh does). INC is the -I directory (default inc, relative to
# the file's directory; a missing one is harmless).
#
# A file may name options in its first line as `// OPTS: -std=c17 -UFOO` (or `/* OPTS: ... */`); they go to both.
#
# Output, one line per file: SAME name | DIFF name KIND, where KIND is
#   diff        both accept, output differs (or the port's exit status is not 0)
#   ftlc-error  FTLC rejects, the port accepts
#   pp-error    FTLC accepts, the port rejects
#   both-error  both reject (not a disagreement)
# Exit status 1 if any DIFF line was printed, 2 on a usage or setup error.
[ $# -ge 3 ] || { echo "usage: check.sh FTLC PP FILE..." >&2; exit 2; }
F=$(realpath "$1") && P=$(realpath "$2") || exit 2
shift 2
W=$(mktemp -d) || exit 2
trap 'rm -rf "$W"' EXIT
export FTLC_NOCACHE=1
: > "$W/e.c"
: > "$W/e.cpp"
"$F" -E -dM "$W/e.c" > "$W/predef.c" || exit 2
"$F" -E -dM "$W/e.cpp" > "$W/predef.cpp" || exit 2
same=0
differ=0
start=$(pwd)
for f in "$@"; do
  cd "$start" || exit 2
  f=$(realpath "$f") || exit 2
  d=$(dirname "$f")
  b=$(basename "$f")
  case $b in *.c | *.h) lang=c ;; *) lang=cpp ;; esac
  opts=$(sed -n '1s|.*OPTS: *||p' "$f" | sed 's|\*/.*||')
  stdopts=""
  for o in $opts; do case $o in -std=* | -ansi) stdopts="$stdopts $o" ;; esac; done
  pre=$W/predef.$lang
  if [ -n "$stdopts" ]; then
    "$F" -E -dM $stdopts "$W/e.$lang" > "$W/pre.$lang" || exit 2
    pre=$W/pre.$lang
  fi
  cd "$d" || exit 2
  # shellcheck disable=SC2086
  if ! timeout 20 "$F" -E $opts -I"${INC:-inc}" "$b" > "$W/want" 2> "$W/ferr"; then
    fok=0
  else
    fok=1
  fi
  # shellcheck disable=SC2086
  timeout 20 "$P" --predef "$pre" --cwd "$d" $opts -I "${INC:-inc}" "$b" > "$W/got" 2> "$W/err"
  rc=$?
  if [ $rc = 0 ] && [ $fok = 1 ] && cmp -s "$W/want" "$W/got"; then
    same=$((same + 1))
    echo "SAME $b"
  elif [ $fok = 1 ] && [ $rc != 0 ]; then
    differ=$((differ + 1))
    echo "DIFF $b pp-error (pp exit $rc: $(head -c 160 "$W/err" | tr '\n' ' '))"
  elif [ $fok = 1 ]; then
    differ=$((differ + 1))
    echo "DIFF $b diff"
  elif [ $rc = 0 ]; then
    differ=$((differ + 1))
    echo "DIFF $b ftlc-error (ftlc: $(head -c 160 "$W/ferr" | tr '\n' ' '))"
  else
    echo "BOTH $b both-error"
  fi
done
echo "same: $same, different: $differ"
[ $differ = 0 ]
