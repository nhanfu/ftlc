// reductions updated inside a branch, and selects on 64-bit elements
#include <stdio.h>
#define N 300
static int a[N], b[N], c[N];
static unsigned ua[N], uc[N];
static long x[N], y[N], z[N];
static unsigned long ux[N], uy[N], uz[N];
__attribute__((noinline)) int pos_sum(const int *s, const int *v, long n) {
    int t = 0;
    for (long i = 0; i < n; i++)
        if (s[i] > 0) t += v[i];
    return t;
}
__attribute__((noinline)) int else_sum(const int *s, const int *v, long n) {
    int t = 4;
    for (long i = 0; i < n; i++) {
        if (s[i] > 2) {
        } else
            t += v[i] * 3;
    }
    return t;
}
__attribute__((noinline)) int arms_both(const int *s, const int *v, long n) {
    int t = 0, u = 0;
    for (long i = 0; i < n; i++) {
        if (s[i] != 0) t ^= v[i];
        else u |= s[i] + v[i];
    }
    return t * 7 + u;
}
__attribute__((noinline)) int two_sums(const int *s, const int *v, long n) {
    int t = 0, u = 0;
    for (long i = 0; i < n; i++) {
        if (s[i] <= 1) {
            t += v[i];
            u += s[i];
        }
    }
    return t * 5 + u;
}
__attribute__((noinline)) int store_and_max(int *d, const int *s, long n) {
    int m = 0;
    for (long i = 0; i < n; i++) {
        if (s[i] > 0) d[i] = s[i];
        if (s[i] > m) m = s[i];
    }
    return m;
}
__attribute__((noinline)) long copy_positive_sum_all(int *d, const int *s, long n) {
    long t = 11;
    for (long i = 0; i < n; i++) {
        if (s[i] > 0) d[i] = s[i];
        t += s[i];
    }
    return t;
}
__attribute__((noinline)) unsigned long copy_sum_unsigned(unsigned *d, const unsigned *s, long n) {
    unsigned long t = 0;
    for (long i = 0; i < n; i++) {
        d[i] = s[i] + 1;
        t += s[i];
    }
    return t;
}
__attribute__((noinline)) void clamp(long *d, const long *s, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] > 0 ? s[i] : 0;
}
__attribute__((noinline)) void pick(long *d, const long *s, const long *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] >= t[i] ? s[i] - t[i] : t[i] * 2 + 7;
}
__attribute__((noinline)) void magnitude(long *d, const long *s, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] < 0 ? -s[i] : s[i];
}
__attribute__((noinline)) void larger(long *d, const long *s, const long *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] > t[i] ? s[i] : t[i];
}
__attribute__((noinline)) void same(long *d, const long *s, const long *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] != t[i] ? s[i] : -1;
}
__attribute__((noinline)) void unsigned_pick(unsigned long *d, const unsigned long *s, const unsigned long *t, long n) {
    for (long i = 0; i < n; i++) d[i] = s[i] < t[i] ? s[i] : t[i] + 1;
}
__attribute__((noinline)) void backwards(long *d, const long *s, long n) {
    for (long i = 0; i < n; i++) d[n - 1 - i] = s[i] > 1 ? s[i] : 7;
}
static unsigned long h;
static void eat_long(const long *v) {
    for (int i = 0; i < N; i++) h = h * 31 + (unsigned long)v[i];
    printf("%lu\n", h);
}
int main(void) {
    long ns[] = {0, 1, 3, 4, 7, 8, 9, 16, 17, 33, 100, 290};
    for (int t = 0; t < 12; t++) {
        long n = ns[t];
        for (int i = 0; i < N; i++) {
            a[i] = (i * 37 + t) % 19 - 6;
            b[i] = (i * 11 + t) % 13 - 4;
            x[i] = (long)a[i] * (i % 5 ? 1 : 3000000000L);
            y[i] = (long)b[i] * (i % 7 ? 1 : 3000000000L);
            ux[i] = (unsigned long)x[i];
            uy[i] = (unsigned long)y[i];
            c[i] = 0;
            ua[i] = (unsigned)a[i] * 97u;
        }
        x[2] = -0x7fffffffffffffffL - 1;
        printf("%d %d %d %d\n", pos_sum(a, b, n), else_sum(a, b, n), arms_both(a, b, n), two_sums(a, b, n));
        printf("%d %d\n", store_and_max(c, a, n), store_and_max(b, b, n));
        printf("%ld %lu\n", copy_positive_sum_all(c, a, n), copy_sum_unsigned(uc, ua, n));
        for (int i = 0; i < N; i++) h = h * 31 + (unsigned long)c[i] + uc[i];
        clamp(z, x, n);
        eat_long(z);
        pick(z, x, y, n);
        eat_long(z);
        magnitude(z, x, n);
        eat_long(z);
        larger(z + 1, x, y, n);
        eat_long(z);
        same(z, x, y, n);
        eat_long(z);
        unsigned_pick(uz, ux, uy, n);
        eat_long((const long *)uz);
        backwards(z, x, n);
        eat_long(z);
        clamp(x, x, n);
        backwards(x + 2, x, n / 2);
        eat_long(x);
    }
    return 0;
}
