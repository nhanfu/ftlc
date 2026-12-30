#!/bin/sh
# Compare a C parser program with the expected AST dumps of corpus/*.c.
#
# usage: run.sh PARSER [FILE...]
#   PARSER is run once per C file; its stdout must equal expected/NAME.expected byte for byte.
#   Without FILE arguments, every corpus/*.c is compared.
#   MODE=stdin (default when PARSER reads the source from stdin) or MODE=arg (PARSER FILE);
#   MODE=auto (the default) tries stdin first and then a file argument.
#   TIMEOUT is the per-file timeout in seconds (default 30).
#
# Exit status: 0 all compared files are the same; 1 a file differs or the program failed;
#              3 the only failures were unsupported files (exit status 3 from PARSER).
here=$(cd "$(dirname "$0")" && pwd)
parser=$1
[ -n "$parser" ] || { echo "usage: run.sh PARSER [FILE...]" >&2; exit 2; }
shift
case "$parser" in /*) ;; *) parser=$(cd "$(dirname "$parser")" && pwd)/$(basename "$parser") ;; esac
[ -x "$parser" ] || { echo "run.sh: $parser is not executable" >&2; exit 2; }
scratch=${TMPDIR:-/tmp}/ccparse-run.$$
mkdir -p "$scratch" || exit 2
trap 'rm -rf "$scratch"' EXIT
mode=${MODE:-auto}
tmo=${TIMEOUT:-30}

run_file() {
  src=$1; out=$2; err=$3
  if [ "$mode" = stdin ]; then
    timeout "$tmo" "$parser" < "$src" > "$out" 2> "$err"
  else
    timeout "$tmo" "$parser" "$src" > "$out" 2> "$err"
  fi
}

probe="$scratch/probe.c"
printf 'int main(void) { return 0; }\n' > "$probe"
if [ "$mode" = auto ]; then
  timeout "$tmo" "$parser" < "$probe" > "$scratch/probe.out" 2>/dev/null; st=$?
  if [ "$st" -eq 0 ] && head -n 1 "$scratch/probe.out" | grep -q '^func main$'; then
    mode=stdin
  else
    timeout "$tmo" "$parser" "$probe" > "$scratch/probe.out" 2>/dev/null; st=$?
    if [ "$st" -eq 0 ] && head -n 1 "$scratch/probe.out" | grep -q '^func main$'; then
      mode=arg
    else
      mode=stdin
    fi
  fi
fi

if [ $# -gt 0 ]; then
  set -- "$@"
else
  set -- "$here"/corpus/*.c
fi

same=0; differ=0; unsupported=0
for src in "$@"; do
  [ -f "$src" ] || { echo "MISSING $src"; differ=$((differ + 1)); continue; }
  base=$(basename "$src")
  name=${base%.c}
  exp="$here/expected/$name.expected"
  if [ ! -f "$exp" ]; then
    echo "NO EXPECTED FILE for $src ($exp)"
    differ=$((differ + 1))
    continue
  fi
  run_file "$src" "$scratch/out" "$scratch/err"; st=$?
  if [ "$st" -eq 3 ] && [ ! -s "$scratch/out" ]; then
    unsupported=$((unsupported + 1)); echo "UNSUPPORTED $src"
  elif [ "$st" -eq 0 ] && cmp -s "$scratch/out" "$exp"; then
    same=$((same + 1))
  else
    differ=$((differ + 1)); echo "DIFFERENT (status $st) $src"
    if [ -n "$VERBOSE" ] || [ "$differ" -le 3 ]; then
      diff -u "$exp" "$scratch/out" | head -25
    fi
  fi
done

echo "parser: $same same, $differ different, $unsupported unsupported"
if [ "$differ" -ne 0 ]; then exit 1; fi
if [ "$unsupported" -ne 0 ]; then exit 3; fi
exit 0
