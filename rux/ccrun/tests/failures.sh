prog a.c hi 0
FTLC_CACHE_DIR=cache; t run a.c
# a directory in the executable's place: the rename fails, the lock file stays
x=$(ls cache/run | grep -v lock); rm "cache/run/$x"; mkdir "cache/run/$x"
t run a.c
FORCE_COLOR=1 t run a.c
t run --diagnostics-format=json a.c
x=$(ls cache/run | grep '\.lock$' | sed 's/\.lock//'); for y in $x; do rm -rf "cache/run/$y"; mkdir "cache/run/$y"; done
t run --diagnostics-format=json a.c
# a directory in the lock file's place: no lock, so no cache
rm -rf cache/run/*; mkdir "cache/run/$(echo "$x" | head -n 1).lock" "cache/run/$(echo "$x" | tail -n 1).lock"
t run a.c 5
t run --diagnostics-format=json a.c 5
runs
TMPDIR="$W/none"; t run --cache=off a.c 6; t --diff-opt a.c 6
TMPDIR="$W/a.c"; t run --cache=off a.c 7
TMPDIR=; t run --cache=off a.c 8
TMPDIR=tmp; t run --cache=off a.c 9; t --diff-opt a.c 9
# a program that breaks its own directory
printf '#include <stdio.h>\n#include <stdlib.h>\nint main(void) { return system("rm -rf tmp/ftlc-*"); }\n' > rm.c
t run --cache=off rm.c
