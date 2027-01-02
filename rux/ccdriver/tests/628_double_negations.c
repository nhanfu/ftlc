// !!x and !(x) == 0 of comparisons, folded to the comparison at -O0
#include <stdio.h>
static int f(int a, int b) { return !!(a < b) + !(a == b) * 10; }
static int g(long a) { int r = (!!(a > 3)) != 0; if (!(!(a < 9))) r += 2; return r; }
static int h(unsigned a, unsigned b) { _Bool x = !!(a < b); return !(!(a >= b) == 0) + x; }
static int k(double d) { return (!!(d < 1.0)) + !((d > 2.0) == 0) * 2; }
static int m(int a) { int c = a > 2; int n = !!c; long w = (long)(a < 7) != 0; return n * 100 + !!(!!(a != 4)) * 10 + (int)w; }
int main(void) {
    for (int i = 0; i < 12; i++)
        printf("%d %d %d %d %d\n", f(i, 5), g(i), h(i, 6), k(i * 0.5), m(i));
    return 0;
}
