// unsigned saturating add and subtract of byte and 16-bit elements
#include <stdio.h>
#define N 300
static unsigned char a[N], b[N], c[N];
static unsigned short p[N], q[N], r[N];
__attribute__((noinline)) void add8(unsigned char *d, unsigned char *s, unsigned char *t, long n) {
    for (long i = 0; i < n; i++) {
        int v = s[i] + t[i];
        d[i] = v > 255 ? 255 : v;
    }
}
__attribute__((noinline)) void sub8(unsigned char *d, unsigned char *s, unsigned char *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] > t[i] ? s[i] - t[i] : 0;
}
__attribute__((noinline)) void add16(unsigned short *d, unsigned short *s, unsigned short *t, long n) {
    for (long i = 0; i < n; i++) {
        int v = s[i] + t[i];
        d[i] = v < 65535 ? v : 65535;
    }
}
__attribute__((noinline)) void sub16(unsigned short *d, unsigned short *s, unsigned short *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] < t[i] ? 0 : s[i] - t[i];
}
int main(void) {
    long ns[] = {0, 1, 15, 16, 31, 32, 33, 64, 100, 299};
    for (int t = 0; t < 10; t++) {
        long n = ns[t];
        for (int i = 0; i < N; i++) {
            a[i] = i * 37 + t, b[i] = i * 101 - t;
            p[i] = i * 3571 + t, q[i] = i * 40503 - t;
            c[i] = 0, r[i] = 0;
        }
        unsigned long h = 0;
        add8(c, a, b, n);
        for (int i = 0; i < N; i++) h = h * 31 + c[i];
        sub8(c, a, b, n);
        for (int i = 0; i < N; i++) h = h * 31 + c[i];
        add16(r, p, q, n);
        for (int i = 0; i < N; i++) h = h * 31 + r[i];
        sub16(r, p, q, n);
        for (int i = 0; i < N; i++) h = h * 31 + r[i];
        printf("%ld %lu\n", n, h);
    }
    return 0;
}
