// conditional sums into a wider accumulator and products of 16-bit elements
#include <stdio.h>
#define N 400
static int a[N];
static short x[N], y[N];
static unsigned short ux[N], uy[N];
__attribute__((noinline)) long pos(int *s, long n) {
    long t = 0;
    for (long i = 0; i < n; i++)
        if (s[i] > 0) t += s[i];
    return t;
}
__attribute__((noinline)) long not_five(int *s, long n) {
    long t = 7;
    for (long i = 0; i < n; i++) t = s[i] == 5 ? t : t + s[i];
    return t;
}
__attribute__((noinline)) long atmost(int *s, int k, long n) {
    long t = 0;
    for (long i = 0; i < n; i++)
        if (s[i] <= k) t += s[i];
    return t;
}
__attribute__((noinline)) long dot(short *p, short *q, long n) {
    long t = 0;
    for (long i = 0; i < n; i++) t += p[i] * q[i];
    return t;
}
__attribute__((noinline)) long sum16(short *p, long n) {
    long t = 1;
    for (long i = 0; i < n; i++) t += p[i];
    return t;
}
__attribute__((noinline)) long dot_unsigned(unsigned short *p, unsigned short *q, long n) {
    long t = 0;
    for (long i = 0; i < n; i++) t += p[i] * q[i];
    return t;
}
int main(void) {
    long ns[] = {0, 1, 3, 4, 7, 8, 9, 16, 31, 100, 399};
    for (int t = 0; t < 11; t++) {
        long n = ns[t];
        for (int i = 0; i < N; i++) {
            a[i] = i % 7 == 0 ? 5 : (i * 48271 + t) % 2000001 - 1000000;
            x[i] = i % 11 == 0 ? -32768 : i * 12345 + t;
            y[i] = i % 11 == 0 ? -32768 : i * 777 - t;
            ux[i] = i * 40503 + t;
            uy[i] = i * 313 % 32768; /* the int product must not overflow */
        }
        printf("%ld %ld %ld %ld %ld %ld %ld\n", n, pos(a, n), not_five(a, n), atmost(a, -12, n), dot(x, y, n), sum16(x, n),
               dot_unsigned(ux, uy, n));
    }
    return 0;
}
