#!/bin/sh
# expect.sh FTLC: (re)write NAME.expect and NAME.status for every input NAME.c / NAME.cpp in cases/. NAME.expect is
# the stdout of `FTLC -E NAME` run in cases/ (the file name in the #line markers is the base name), NAME.status is `ok`
# when FTLC accepts the file and `error` when it rejects it. Only the reference writes these files.
[ $# = 1 ] || { echo "usage: expect.sh FTLC" >&2; exit 2; }
D=$(cd "$(dirname "$0")" && pwd)
F=$(realpath "$1") || exit 2
export FTLC_NOCACHE=1
cd "$D/cases" || exit 2
for f in *.c *.cpp; do
  [ -f "$f" ] || continue
  n=${f%.*}
  if timeout 20 "$F" -E -Iinc "$f" > "$n.expect" 2> /dev/null; then
    echo ok > "$n.status"
  else
    echo error > "$n.status"
    : > "$n.expect"
  fi
  echo "$n: $(cat "$n.status")"
done
