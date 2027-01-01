#include <stdio.h>
static int n; static int next(void){ return ++n; } static const char *nm(const char *s){ return s ?: "none"; }
int main(void){ int x = 0 ?: 7, y = next() ?: 100; long z = (x - 7) ?: 5L; double d = 0.0 ?: 2.5; int *p = 0, q = 3; int *r = p ?: &q;
 printf("%d %d %ld %g %d %d %s %s\n", x, y, z, d, *r, n, nm(0), nm("a")); return 0; }
