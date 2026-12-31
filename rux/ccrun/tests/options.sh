prog a.c hi 0
t run
t run --
t run -O2
t run -O2 --
t --diff-opt
t --diff-opt --
t -O2 --diff-opt
t run --diff-opt
for o in -o -ofile -openmp -c -S -E -M -MM -fsyntax-only --emit-ir --version -V --fix --fix-dry-run --cache=x --cache= --cache=stats; do
  t run $o a.c
  t --diff-opt $o a.c
  t run --diff-opt $o a.c
done
t run -x
t run -D
t run -include
t run -x c
t run --help
t run -h
t run -O2 --help
t run -O2 a.c --help
t run -- --help
t --diff-opt --help
t --diff-opt -h a.c
t run --diff-opt --help
t -O2 --diff-opt -h
t run --cache a.c
t run --cache=on a.c
t run --cache=off a.c
t run --cache=off --cache=on a.c
t run --cache --cache=off a.c
t run -nonsense a.c
t run -Dx=1 -Wall -Wextra -std=c11 a.c b
t run ''
t run a.c ''
t run nofile.c
t run nofile
t run -I
t -I run --diff-opt a.c
runs
