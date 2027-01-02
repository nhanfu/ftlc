// a zero stored and then overwritten: the halves no later store covers stay zero
#include <stdio.h>

struct s { long a, b; int c, d; };

static int seen;
static int g(int x) { seen += x; return x * 2; }
static void show(const void *p, int n) {
    const unsigned char *c = p;
    unsigned h = 0;
    for (int i = 0; i < n; i++) h = h * 131 + c[i];
    printf("%u ", h);
}

static int f(int x, long y) {
    struct s p = { y, x };
    int arr[4] = { 0 };
    arr[1] = x; arr[0] = 3;
    long z = 0; z = x;
    long w = 0; *(int *)&w = x;
    long v = 0; v = (unsigned)x;
    int q = 0; q = g(x);
    struct s r = {0}; r.c = x + 1; r.a = y / x;
    long t = 0; long *pt = &t; long before = *pt; t = y;
    show(&p, sizeof p.a + sizeof p.b); show(arr, sizeof arr); show(&z, 8); show(&w, 8); show(&v, 8);
    show(&r, sizeof r.a + sizeof r.b + 4);
    printf("%ld %ld %d\n", before, t, q);
    return q;
}

int main(void) {
    f(-5, 100);
    f(7, -1);
    printf("%d\n", seen);
    return 0;
}
