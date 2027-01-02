// unsigned compares that feed a select
#include <stdio.h>
#define N 200
static unsigned a[N], b[N], c[N];
__attribute__((noinline)) void lt(unsigned *d, unsigned *s, unsigned *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] < t[i] ? s[i] + 1 : t[i];
}
__attribute__((noinline)) void le(unsigned *d, unsigned *s, unsigned *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] <= t[i] ? t[i] - s[i] : s[i];
}
__attribute__((noinline)) void gt(unsigned *d, unsigned *s, unsigned k, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] > k ? k : s[i] ^ 3u;
}
__attribute__((noinline)) void ge(unsigned *d, unsigned *s, unsigned *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] >= t[i] ? s[i] : 0u;
}
int main(void) {
    long ns[] = {0, 1, 7, 8, 9, 16, 17, 33, 100, 200};
    for (int t = 0; t < 10; t++) {
        long n = ns[t];
        for (int i = 0; i < N; i++) {
            a[i] = 0;
            b[i] = i * 2654435761u + t;
            c[i] = i % 5 == 0 ? b[i] : (unsigned)i * 40503u * 65537u;
        }
        unsigned long h = 0;
        lt(a, b, c, n);
        for (int i = 0; i < N; i++) h = h * 31 + a[i];
        le(a, b, c, n);
        for (int i = 0; i < N; i++) h = h * 31 + a[i];
        gt(a, b, 0x80000005u, n);
        for (int i = 0; i < N; i++) h = h * 31 + a[i];
        ge(a, b, c, n);
        for (int i = 0; i < N; i++) h = h * 31 + a[i];
        printf("%ld %lu\n", n, h);
    }
    return 0;
}
