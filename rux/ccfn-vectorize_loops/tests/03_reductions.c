// Sum, and, or, xor reductions over 32 and 64 bit lanes, alone, paired and next
// to a store, with counted and constant bounds, over lengths with a remainder.
#include <stdio.h>
#define N 1000
static int a[N], b[N], c[N];
static long l[N];

__attribute__((noinline)) static int sum(long n) { int s = 7; for (long i = 0; i < n; i++) s += a[i]; return s; }
__attribute__((noinline)) static int sumk(void) { int s = 0; for (long i = 0; i < N; i++) s += a[i]; return s; }
__attribute__((noinline)) static long sum64(long n) { long s = -3; for (long i = 0; i < n; i++) s += l[i]; return s; }
__attribute__((noinline)) static long sum64k(void) { long s = 0; for (long i = 0; i < N; i++) s += l[i]; return s; }
__attribute__((noinline)) static int xorr(long n) { int s = 99; for (long i = 0; i < n; i++) s ^= b[i]; return s; }
__attribute__((noinline)) static int andk(void) { int s = -1; for (long i = 0; i < N; i++) s &= a[i] | 5; return s; }
__attribute__((noinline)) static int orr(long n) { int s = 0; for (long i = 0; i < n; i++) s |= b[i]; return s; }
__attribute__((noinline)) static int two(long n) { int s = 0, t = 1; for (long i = 0; i < n; i++) { s += a[i]; t ^= b[i]; } return s * 31 + t; }
__attribute__((noinline)) static int expr(long n) { int s = 0; for (long i = 0; i < n; i++) s += a[i] * b[i] + 3; return s; }
__attribute__((noinline)) static int store(long n) { int s = 0; for (long i = 0; i < n; i++) { s += b[i]; c[i] = b[i] + 1; } return s + c[n / 2]; }
__attribute__((noinline)) static int ptr(const int *p, long n) { int s = 0; for (long i = 0; i < n; i++) s += p[i]; return s; }

int main(void) {
    static const long lens[] = {0, 1, 7, 8, 15, 16, 17, 31, 32, 33, 999, N};
    for (long i = 0; i < N; i++) {
        a[i] = (int)(i * 100003 - 7000);
        b[i] = (int)(i * 2654435761u);
        l[i] = i * 1000000007L - 5;
    }
    printf("%d %ld %d\n", sumk(), sum64k(), andk());
    for (int t = 0; t < (int)(sizeof lens / sizeof *lens); t++) {
        long n = lens[t];
        printf("%ld %d %ld %d %d %d %d %d %d\n", n, sum(n), sum64(n), xorr(n), orr(n), two(n), expr(n), store(n),
               ptr(a + (N - n), n));
    }
    return 0;
}
