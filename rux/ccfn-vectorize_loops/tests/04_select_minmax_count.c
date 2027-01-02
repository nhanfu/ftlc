// Compares and selects over 32 bit lanes: min and max reductions (signed and
// unsigned), counts, conditional sums, and element-wise selects, over lengths
// with a remainder and values on both sides of every test.
#include <stdio.h>
#define N 1000
static int a[N], b[N], c[N];

__attribute__((noinline)) static int maxr(long n) { int s = -5; for (long i = 0; i < n; i++) s = a[i] > s ? a[i] : s; return s; }
__attribute__((noinline)) static int minr(long n) { int s = 100; for (long i = 0; i < n; i++) s = a[i] < s ? a[i] : s; return s; }
__attribute__((noinline)) static int gemax(long n) { int s = 0; for (long i = 0; i < n; i++) s = s >= a[i] ? s : a[i]; return s; }
__attribute__((noinline)) static unsigned umax(long n) { unsigned s = 3; for (long i = 0; i < n; i++) s = (unsigned)a[i] > s ? (unsigned)a[i] : s; return s; }
__attribute__((noinline)) static unsigned umin(long n) { unsigned s = -2u; for (long i = 0; i < n; i++) s = (unsigned)b[i] < s ? (unsigned)b[i] : s; return s; }
__attribute__((noinline)) static int maxk(void) { int s = 0; for (long i = 0; i < N; i++) s = b[i] > s ? b[i] : s; return s; }
__attribute__((noinline)) static int csum(long n) { int s = 1; for (long i = 0; i < n; i++) if (a[i] > 3) s += a[i]; return s; }
__attribute__((noinline)) static int count(long n) { int s = 0; for (long i = 0; i < n; i++) s += a[i] == 7; return s; }
__attribute__((noinline)) static int countne(long n) { int s = 0; for (long i = 0; i < n; i++) s += a[i] != b[i]; return s; }
__attribute__((noinline)) static int countle(long n) { int s = 0; for (long i = 0; i < n; i++) s += a[i] <= 7; return s; }
__attribute__((noinline)) static int countge(long n) { int s = 0; for (long i = 0; i < n; i++) s += a[i] >= b[i]; return s; }
__attribute__((noinline)) static void absv(long n) { for (long i = 0; i < n; i++) c[i] = a[i] > 0 ? a[i] : -a[i]; }
__attribute__((noinline)) static void maxv(long n) { for (long i = 0; i < n; i++) c[i] = a[i] > b[i] ? a[i] : b[i]; }
__attribute__((noinline)) static void cap(long n) { for (long i = 0; i < n; i++) c[i] = a[i] < 10 ? a[i] : 10; }
__attribute__((noinline)) static void eqsel(long n) { for (long i = 0; i < n; i++) c[i] = a[i] == b[i] ? 1 : a[i]; }
__attribute__((noinline)) static void negv(long n) { for (long i = 0; i < n; i++) c[i] = -a[i]; }

static unsigned long hash(void) {
    unsigned long h = 1469598103934665603UL;
    for (long i = 0; i < N; i++) h = (h ^ (unsigned)c[i]) * 1099511628211UL;
    return h;
}

int main(void) {
    static const long lens[] = {0, 1, 7, 8, 9, 15, 16, 17, 33, 999, N};
    for (long i = 0; i < N; i++) {
        a[i] = i % 11 == 0 ? 7 : (int)(i * 2654435761u) % 5000;
        b[i] = i % 5 == 0 ? a[i] : (int)(i * 40503u) - 20000;
    }
    printf("%d\n", maxk());
    for (int t = 0; t < (int)(sizeof lens / sizeof *lens); t++) {
        long n = lens[t];
        printf("%ld %d %d %d %u %u %d %d %d %d %d", n, maxr(n), minr(n), gemax(n), umax(n), umin(n), csum(n), count(n),
               countne(n), countle(n), countge(n));
        absv(n); printf(" %lx", hash());
        maxv(n); printf(" %lx", hash());
        cap(n); printf(" %lx", hash());
        eqsel(n); printf(" %lx", hash());
        negv(n); printf(" %lx\n", hash());
    }
    return 0;
}
