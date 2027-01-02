// addresses with a constant or invariant offset, in place and with loops that carry a value between iterations
#include <stdio.h>
#define N 400
static int a[3 * N], b[3 * N];
static unsigned char c[3 * N];
static long d[3 * N];
__attribute__((noinline)) void next1(int *p, int *q, long n) { for (long i = 0; i < n; i++) p[i] = q[i + 1] + q[i]; }
__attribute__((noinline)) void prop(int *p, long n) { for (long i = 0; i < n; i++) p[i + 1] = p[i] + 1; }
__attribute__((noinline)) void pull(int *p, long n) { for (long i = 0; i < n; i++) p[i] = p[i + 1] + 1; }
__attribute__((noinline)) void var(int *p, int *q, long n, long m) { for (long i = 0; i < n; i++) p[i] = q[i + m] + 1; }
__attribute__((noinline)) void row(int *p, int *q, long n, long m) { for (long i = 0; i < n; i++) p[m * 8 + i] = q[i - m] + 3; }
__attribute__((noinline)) void bytes(unsigned char *p, unsigned char *q, long n, long m) {
    for (long i = 0; i < n; i++) p[i + 2] = q[i + m] + 1;
}
__attribute__((noinline)) void longs(long *p, long *q, long n, long m) { for (long i = 0; i < n; i++) p[i + m] = q[i + 3] ^ 9; }
__attribute__((noinline)) long sums(int *p, long n, long m) {
    long t = 0;
    for (long i = 0; i < n; i++) t += p[i + m];
    return t;
}
__attribute__((noinline)) void nest(int *p, int *q, long rows) {
    for (long r = 0; r < rows; r++)
        for (long i = 0; i < 16; i++) p[r * 16 + i] = q[r * 16 + i] * 3;
}
static long hash(void) {
    long h = 0;
    for (int i = 0; i < 3 * N; i++) h = h * 31 + a[i] + b[i] * 5L + c[i] * 7L + d[i] * 11L;
    return h;
}
int main(void) {
    long ns[] = {0, 1, 7, 8, 9, 16, 17, 33, 100, 390};
    for (int t = 0; t < 10; t++) {
        long n = ns[t], m = t + 1;
        for (int i = 0; i < 3 * N; i++) a[i] = i * 11 + t, b[i] = 5 * i - t, c[i] = i * 3 + t, d[i] = i * 100003L;
        next1(a, b, n);
        next1(a, a, n);
        next1(a + 1, a, n);
        prop(b, n);
        pull(b, n);
        var(a, b, n, m);
        var(a, a, n, m);
        var(a + 2, a, n, 0);
        row(a, b, n, m);
        row(b, b, n, 1);
        bytes(c, c + 40, n, m);
        bytes(c, c, n, m);
        longs(d, d + 500, n, m);
        longs(d, d, n, m);
        nest(a, b, n / 16);
        nest(b + 4, b, n / 16);
        printf("%ld %ld %ld %ld\n", n, sums(a, n, m), sums(b, n, 7), hash());
    }
    return 0;
}
