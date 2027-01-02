// loads and stores that happen only in the iterations a condition picks
#include <stdio.h>
#include <sys/mman.h>
#define N 300
static int a[N], b[N], c[N];
static long x[N], y[N], z[N];
__attribute__((noinline)) void only_then(int *d, int *s, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] > 5) d[i] = s[i] * 2;
}
__attribute__((noinline)) void both(int *d, int *s, int *t, long n) {
    for (long i = 0; i < n; i++) {
        if (s[i] > 5) d[i] = t[i];
        else d[i] = 0;
    }
}
__attribute__((noinline)) void only_else(int *d, int *s, int *t, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] <= 3) {
        } else
            d[i] = t[i] + 1;
}
__attribute__((noinline)) void equal(int *d, int *s, int *t, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] == 7) d[i] = t[i];
}
__attribute__((noinline)) void differ(int *d, int *s, int *t, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] != 7) d[i] = t[i] ^ s[i];
        else d[i] = 1;
}
__attribute__((noinline)) void at_least(int *d, int *s, int k, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] >= k) d[i] = k;
}
__attribute__((noinline)) void below(unsigned *d, unsigned *s, unsigned *t, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] < t[i]) d[i] = t[i] - s[i];
}
__attribute__((noinline)) void wide(long *d, long *s, long *t, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] > t[i]) d[i] = s[i] - t[i];
        else d[i] = t[i];
}
__attribute__((noinline)) void wide_u(unsigned long *d, unsigned long *s, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] >= 1000ul) d[i] = s[i] + 1;
}
static long hash(void) {
    long h = 0;
    for (int i = 0; i < N; i++) h = h * 31 + a[i] + b[i] * 5L + c[i] * 7L + x[i] * 11 + y[i] * 13 + z[i] * 17;
    return h;
}
int main(void) {
    long ns[] = {0, 1, 7, 8, 9, 16, 17, 33, 100, 290};
    for (int t = 0; t < 10; t++) {
        long n = ns[t];
        for (int i = 0; i < N; i++) {
            a[i] = i % 13 - 4 + t, b[i] = i % 17 - 5, c[i] = i * 3;
            x[i] = (i % 11 - 5) * 10000000019L, y[i] = (i % 7 - 3) * 10000000019L, z[i] = i;
        }
        only_then(a, b, n);
        only_then(a, a, n);
        both(c, b, a, n);
        both(a + 1, a, b, n);
        only_else(a, b, c, n);
        equal(a, b, c, n);
        differ(c, b, a, n);
        at_least(a, b, 4, n);
        below((unsigned *)a, (unsigned *)b, (unsigned *)c, n);
        wide(z, x, y, n);
        wide(x, x, y, n);
        wide_u((unsigned long *)y, (unsigned long *)z, n);
        printf("%ld %ld\n", n, hash());
    }
    /* elements the condition skips lie in a page that may not be touched */
    char *m = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    mprotect(m + 4096, 4096, PROT_NONE);
    int *edge = (int *)(m + 4096) - 20;
    for (int i = 0; i < N; i++) b[i] = i < 20 ? 9 : 0, c[i] = i;
    only_then(edge, b, 64);
    both(a, b, edge, 64);
    long h = 0;
    for (int i = 0; i < 20; i++) h = h * 31 + edge[i] + a[i];
    printf("edge %ld\n", h);
    return 0;
}
