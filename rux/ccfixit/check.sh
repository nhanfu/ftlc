#!/bin/sh
# Compares ccfixit.rux with the reference harness ref/fixit_ref.cpp (FTLC's real fixit.cpp).
# usage: [REF=/path/to/fixit_ref] check.sh [TEST_DIR_OR_NAME...]   (default: every directory of tests/)
# RUL_LANG must name the Rux checkout.  If REF is unset and FTLC_SRC names an FTLC source tree, the reference is
# built with ref/build.sh into $TMPDIR (this takes several minutes).  Scratch files go to $TMPDIR.
D=$(cd "$(dirname "$0")" && pwd) || exit 2
root=${RUL_LANG:?set RUL_LANG to the Rux checkout, built with bash rux/bootstrap.sh}
scratch=${TMPDIR:-/tmp}/ccfixit-check.$$
mkdir -p "$scratch" || exit 2
cleanup() {
  chmod -R u+rwX "$scratch" 2>/dev/null
  rm -rf "$scratch"
}
trap cleanup EXIT

timeout 300 "$root/rux/build/ruxc" --lib="$D" "$D/ccfixit.rux" "$scratch/ccfixit" || { echo "FAIL build ccfixit"; exit 1; }

ref=${REF:-}
if [ -z "$ref" ]; then
  if [ -n "$FTLC_SRC" ]; then
    ref="$scratch/fixit_ref"
    timeout 900 sh "$D/ref/build.sh" "$FTLC_SRC" "$ref" || { echo "FAIL build reference"; exit 1; }
  else
    echo "set REF to the built ref/fixit_ref binary (see README.md)" >&2
    exit 2
  fi
fi
[ -x "$ref" ] || { echo "reference is not executable: $ref" >&2; exit 2; }

tree_sig() {
  ( cd "$1" && find . -mindepth 1 -printf '%y %m %p %l\n' | LC_ALL=C sort | while IFS= read -r entry; do
      printf '%s\n' "$entry"
      set -- $entry
      if [ "$1" = f ]; then
        # path may contain no spaces in the tests; print the hash of every regular file
        printf '  sha %s\n' "$(sha256sum "$3" | cut -d' ' -f1)"
      fi
    done )
}

names=""
for a in "$@"; do
  if [ -d "$a" ]; then
    names="$names $a"
  elif [ -d "$D/tests/$a" ]; then
    names="$names $D/tests/$a"
  else
    echo "no such test: $a" >&2
    exit 2
  fi
done
if [ -z "$names" ]; then
  for d in "$D"/tests/*/; do
    [ -d "$d" ] && names="$names ${d%/}"
  done
fi

pass=0
fail=0
for t in $names; do
  name=$(basename "$t")
  rw="$scratch/ref/$name"
  uw="$scratch/rux/$name"
  mkdir -p "$rw" "$uw" || exit 2
  if [ -d "$t/files" ]; then
    cp -a "$t/files/." "$rw/" || exit 2
    cp -a "$t/files/." "$uw/" || exit 2
  fi
  ( cd "$rw" && timeout 60 "$ref" < "$t/input" ) > "$scratch/ref.out" 2> "$scratch/ref.err"
  rrc=$?
  ( cd "$uw" && timeout 60 "$scratch/ccfixit" < "$t/input" ) > "$scratch/rux.out" 2> "$scratch/rux.err"
  urc=$?
  tree_sig "$rw" > "$scratch/ref.tree"
  tree_sig "$uw" > "$scratch/rux.tree"
  if [ "$rrc" = "$urc" ] && cmp -s "$scratch/ref.out" "$scratch/rux.out" \
     && cmp -s "$scratch/ref.err" "$scratch/rux.err" && cmp -s "$scratch/ref.tree" "$scratch/rux.tree"; then
    pass=$((pass + 1))
  else
    fail=$((fail + 1))
    echo "FAIL $name (ref rc=$rrc, rux rc=$urc)"
    [ -z "$VERBOSE" ] || {
      diff -u "$scratch/ref.out" "$scratch/rux.out" | head -40
      diff -u "$scratch/ref.err" "$scratch/rux.err" | head -40
      diff -u "$scratch/ref.tree" "$scratch/rux.tree" | head -40
    }
  fi
done
echo "ccfixit: $pass same, $fail different"
[ "$fail" -eq 0 ]
