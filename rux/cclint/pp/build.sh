#!/bin/sh
# build.sh OUT: build ccpp, the preprocessor cclint reads through, into OUT. It compiles the parts of rux/pp as they
# are, with its output part replaced by cclpos.rux. RUL_LANG is the built Rux checkout.
here=$(cd "$(dirname "$0")" && pwd)
rux=$(cd "$here/../.." && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
out=${1:?usage: build.sh OUT}
dir=$(mktemp -d) || exit 2
trap 'rm -rf "$dir"' EXIT
mkdir "$dir/parts" || exit 2
for f in "$rux"/pp/parts/*.rux; do
  case ${f##*/} in core.rux | output.rux) ;; *) cp "$f" "$dir/parts/" || exit 2 ;; esac
done
sed 's/^part parts\.output$/part parts.cclpos/' "$rux/pp/parts/core.rux" > "$dir/parts/core.rux" || exit 2
grep -q '^part parts\.cclpos$' "$dir/parts/core.rux" || { echo "build.sh: rux/pp has no part parts.output"; exit 2; }
cp "$here/cclpos.rux" "$dir/parts/" && cp "$here/ccpp.rux" "$dir/" || exit 2
timeout 900 "$root/rux/build/ruxc" --lib="$dir" "$dir/ccpp.rux" "$out"
