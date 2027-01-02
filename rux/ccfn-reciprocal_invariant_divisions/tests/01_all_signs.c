// loop-invariant divisors, every operator, with the values where a reciprocal can go wrong
#include <stdio.h>

#define N 14
static const int vals[N] = { 0, 1, -1, 2, -2, 3, 7, -7, 641, 65536, 1000000007, 2147483647, -2147483647, -2147483647 - 1 };

__attribute__((noinline)) static unsigned long quot(const int *x, int d) {
    unsigned long h = 0;
    for (int i = 0; i < N; i++) {
        int a = x[i];
        if (d == -1 && a == -2147483647 - 1) continue;
        h = h * 31 + (unsigned)(a / d);
    }
    return h;
}
__attribute__((noinline)) static unsigned long rem(const int *x, int d) {
    unsigned long h = 0;
    for (int i = 0; i < N; i++) {
        int a = x[i];
        if (d == -1 && a == -2147483647 - 1) continue;
        h = h * 31 + (unsigned)(a % d);
    }
    return h;
}
__attribute__((noinline)) static unsigned long uquot(const int *x, unsigned d) {
    unsigned long h = 0;
    for (int i = 0; i < N; i++) h = h * 31 + (unsigned)x[i] / d;
    return h;
}
__attribute__((noinline)) static unsigned long urem_(const int *x, unsigned d) {
    unsigned long h = 0;
    for (int i = 0; i < N; i++) h = h * 31 + (unsigned)x[i] % d;
    return h;
}
// a constant dividend, and a divisor that is zero in a loop that does not run
__attribute__((noinline)) static unsigned const_dividend(unsigned d, int n) {
    unsigned s = 0;
    for (int i = 0; i < n; i++) s += 4294967295u / d + 100u % d + i;
    return s;
}
// two loops, nested: the inner divisor changes in the outer one
__attribute__((noinline)) static long nested(int n, int m) {
    long s = 0;
    for (int i = 1; i < n; i++)
        for (int j = -m; j < m; j++) s = s * 3 + j / i + j % i + (unsigned)j / (unsigned)(i + 1);
    return s;
}

int main(void) {
    for (int k = 0; k < N; k++) {
        int d = vals[k];
        if (d == 0) continue;
        printf("%d: %lu %lu %lu %lu %u\n", d, quot(vals, d), rem(vals, d), uquot(vals, d), urem_(vals, d), const_dividend(d, 3));
    }
    printf("%u %u\n", const_dividend(0, 0), const_dividend(1, 5));
    printf("%ld %ld\n", nested(9, 50), nested(1, 5));
    return 0;
}
