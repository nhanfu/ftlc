cat > m.c <<'END'
#include <stdio.h>
int f(void);
int main(int c, char** v) { printf("%d %d %s\n", f(), c, c > 1 ? v[1] : "-"); return 0; }
END
echo 'int f(void) { return 42; }' > f.c
echo 'int f(void) { return 43; }' > g.c
t run m.c f.c -- a1
t run m.c g.c --
t run m.c f.c
t run m.c f.c a1
t run m.c f.c a1 --
t run m.c f.c missing.c -- x
t --diff-opt m.c f.c
t --diff-opt m.c f.c -- q
t --diff-opt m.c f.c q
t --diff-opt --diagnostics-format=json m.c f.c q
t run --diagnostics-format=json m.c f.c q
"$FTLC" -c f.c -o f.o
"$FTLC" -c g.c -o 'g one.lo'
t run m.c f.o --
t run m.c 'g one.lo' -- z
t run m.c f.o
cp m.c main; t run main f.c --
t run -x c main f.c --
printf 'extern "C" int f(); int main() { return f(); }\n' > cxx
t run cxx f.c -- 1
t run cxx f.o --
t --diff-opt cxx f.c
cp f.c dir.c.txt; mkdir d.c; t run m.c f.c d.c -- 1
runs
