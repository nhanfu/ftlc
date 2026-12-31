#!/bin/sh
# Compares ccupgrade.rux with `ftlc upgrade` of a real FTLC 0.5.5.
# usage: FTLC=/path/to/ftlc [FUZZ=200] [SEED=1] [VERBOSE=1] [SHOW=1] sh check.sh [CASE...]
#        (default: every file of tests/cases, then FUZZ random versions and checksum lists)
# RUL_LANG must name the Rux checkout, built with bash rux/bootstrap.sh. FTLC is the reference binary (x86-64 Linux,
# version 0.5.5); only copies of it run, because the command replaces the program that runs it. There is no network:
# the only curl and wget on the PATH of both programs is tests/fake-tool.sh. Scratch files go to $TMPDIR.
#
# A case is a shell file that sets the server up and calls `run ARGS...` (see the functions below). It runs twice, for
# the reference and for the port, at the same path, and these must be the same byte for byte: exit status, stdout and
# stderr of each run, the log of the fake tool (its arguments), and the tree that is left (names, modes, contents; the
# program that was not replaced counts as ORIGINAL). A case that needs a mount namespace is skipped without one.
D=$(cd "$(dirname "$0")" && pwd) || exit 2
root=${RUL_LANG:?set RUL_LANG to the Rux checkout, built with bash rux/bootstrap.sh}
: "${FTLC:?set FTLC to the reference binary, an ftlc 0.5.5}"
[ -x "$FTLC" ] || { echo "reference is not executable: $FTLC" >&2; exit 2; }
PY=$(command -v python3) || { echo "python3 is needed" >&2; exit 2; }
UNSHARE=$(command -v unshare)
SETARCH=$(command -v setarch)
scratch=$(mktemp -d "${TMPDIR:-/tmp}/ccupgrade-check.XXXXXX") || exit 2
trap 'rm -rf "${scratch:?}"' EXIT
trap 'exit 2' INT TERM

timeout 900 "$root/rux/build/ruxc" "$D/ccupgrade.rux" "$scratch/ccupgrade" || { echo "FAIL build ccupgrade"; exit 1; }

R=$scratch/run
S=$R/srv

# ---- the functions of the cases ----
latest() { printf '%s\n' "$1" > "$S/latest.body"; }
# the new program, and the checksum list with other hosts around it
asset() { printf '%s' "$1" > "$S/asset.body"; }
sums() {
  {
    printf '%064d  ftlc-a64-linux\n' 7
    printf '%s  ftlc-x64-linux\n' "$(sha256sum < "$S/asset.body" | cut -d' ' -f1)"
    printf '%064d  ftlc-a64-macos\n' 8
  } > "$S/sums.body"
}
release() { asset "new program $1"; sums; }
rc() { printf %s "$2" > "$S/$1.rc"; }
http() { printf %s "$2" > "$S/$1.http"; }
hook() { cat > "$S/$1.hook"; }
tool() { cp "$D/tests/fake-tool.sh" "$1" && chmod 755 "$1"; }
program() { cp "$binary" "$1" && chmod 755 "$1"; }
no_tools() { rm -f "$R/tools/curl"; }
wget_only() { no_tools; tool "$R/tools/wget"; }
setenv() { envs="$envs $1"; }
need_mounts() {
  "$UNSHARE" -m /bin/sh -c 'mount --bind /tmp /tmp' 2>/dev/null || { : > "$scratch/skip"; exit 0; }
}
run() {
  n=$((n + 1))
  # shellcheck disable=SC2086
  (
    cd "$R" || exit 99
    if [ "$side" = ref ]; then set -- upgrade "$@"; fi
    # $wrap is a command that gets the program and its arguments
    exec timeout 60 env -i PATH="$path" FAKE="$S" TMPDIR="$tmpdir" $envs $wrap "$exe" "$@"
  ) > "$scratch/$side/$n.out" 2> "$scratch/$side/$n.err" < /dev/null
  st=$?
  echo "rc $st" > "$scratch/$side/$n.rc"
  # FTLC runs its command in a second thread, which can write one more message while the signal handler of the first
  # thread ends the program (see README.md): what it wrote in that case is not compared
  if [ "$side" = ref ]; then
    case $st in 130|143) : > "$scratch/$side/$n.err" ;; esac
  fi
}

one_side() {   # one_side CASE_FILE
  rm -rf "${scratch:?}/run" "${scratch:?}/$side"
  mkdir -p "$R/bin" "$R/tools" "$R/tmp" "$S" "$scratch/$side" || exit 2
  if [ "$side" = ref ]; then binary=$FTLC; else binary=$scratch/ccupgrade; fi
  original=$(sha256sum < "$binary")
  (
    n=0 envs= wrap= exe=$R/bin/ftlc path=$R/tools tmpdir=$R/tmp
    umask 022
    program "$exe"
    tool "$R/tools/curl"
    # shellcheck disable=SC1090
    . "$1"
  )
  (
    cd "$R" && find . -mindepth 1 -path ./srv -prune -o -printf '%y %m %p\n' | LC_ALL=C sort | while IFS= read -r e; do
      f=${e#? * }
      if [ -f "$f" ]; then
        sum=$(sha256sum < "$f")
        [ "$sum" != "$original" ] || sum=ORIGINAL
        printf '%s %s\n' "$e" "$sum"
      else
        printf '%s\n' "$e"
      fi
    done | sed 's/-upgrade-[A-Za-z0-9]\{6\}/-upgrade-RANDOM/'
  ) > "$scratch/$side/tree"
  if [ -f "$S/log" ]; then cp "$S/log" "$scratch/$side/log"; fi
}

same=0 different=0 skipped=0
compare() {   # compare NAME CASE_FILE
  rm -f "$scratch/skip"
  side=ref; one_side "$2"
  if [ -f "$scratch/skip" ]; then skipped=$((skipped + 1)); echo "SKIP $1"; return; fi
  side=rux; one_side "$2"
  if [ ! -f "$scratch/ref/1.rc" ]; then
    different=$((different + 1)); echo "FAIL $1 (it ran nothing)"
  elif diff -r "$scratch/ref" "$scratch/rux" > "$scratch/diff" 2>&1; then
    same=$((same + 1))
  else
    different=$((different + 1)); echo "FAIL $1"
    [ -z "$VERBOSE" ] || head -40 "$scratch/diff"
  fi
  [ -z "$SHOW" ] || { echo "== $1"; head -c 3000 "$scratch"/ref/*; echo; }
}

if [ $# -gt 0 ]; then
  for a in "$@"; do
    [ -f "$D/tests/cases/$a" ] || { echo "no such case: $a" >&2; exit 2; }
    compare "$a" "$D/tests/cases/$a"
  done
else
  for f in "$D"/tests/cases/*; do compare "${f##*/}" "$f"; done
  count=${FUZZ:-200}
  mkdir "$scratch/fuzz" || exit 2
  "$PY" -I "$D/tests/gen.py" "${SEED:-1}" "$count" "$scratch/fuzz" || { echo "FAIL gen.py"; exit 1; }
  # 10 random inputs in one case
  b=0
  while [ "$b" -lt "$count" ]; do
    cat > "$scratch/fuzzcase" <<END
k=$b
while [ \$k -lt $((b + 10)) ] && [ \$k -lt $count ]; do
  cp "$scratch/fuzz/\$k.latest" "\$S/latest.body"
  cp "$scratch/fuzz/\$k.sums" "\$S/sums.body"
  run "\$(cat "$scratch/fuzz/\$k.arg")" --check
  run --check
  k=\$((k + 1))
done
END
    compare "random $b" "$scratch/fuzzcase"
    b=$((b + 10))
  done
fi
echo "ccupgrade: $same same, $different different, $skipped skipped"
[ "$different" -eq 0 ]
