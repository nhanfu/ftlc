printf '#include <stdlib.h>\n#include <signal.h>\nint main(int c, char** v) { int n = atoi(v[1]); if (n < 0) { signal(-n, SIG_DFL); raise(-n); } return n; }\n' > e.c
for n in 0 1 2 63 64 126 127 200 255 256; do t run e.c $n; t run --cache=off e.c $n; done
for n in 6 9 11 13 14 15; do t run --cache=off e.c -$n; t --diff-opt e.c -$n; done
t --diff-opt e.c 200
echo 'int main( { }' > bad.c
t run bad.c
t run --cache=off bad.c
t run bad.c e.c 4
t --diff-opt bad.c
echo 'int g(void); int main(void) { return g(); }' > link.c
t run link.c
t --diff-opt link.c
printf 'int main(void) { int x; return 0; }' > w.c
t run -Wall w.c
t run -Wall w.c
t run -Wall -Werror w.c
t --diff-opt -Wall w.c
runs
