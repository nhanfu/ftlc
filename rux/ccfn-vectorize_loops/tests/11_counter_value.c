// the counter as an i32 lane value, alone, with loads, from a non-zero start and against a reversed walk
#include <stdio.h>
#define N 300
static int a[N], b[N];
__attribute__((noinline)) void ramp(int *d, long n) { for (long i = 0; i < n; i++) d[i] = (int)i * 3 + 1; }
__attribute__((noinline)) void plus(int *d, int *s, long n) { for (long i = 0; i < n; i++) d[i] = s[i] + (int)i; }
__attribute__((noinline)) void from(int *d, int *s, long lo, long n) {
    for (long i = lo; i < n; i++) d[i] = s[i] - (int)i * 2;
}
__attribute__((noinline)) void back(int *d, int *s, long n) {
    for (long i = 0; i < n; i++) d[i] = s[n - 1 - i] + (int)i;
}
__attribute__((noinline)) long last(int *d, long n) {
    int v = 0;
    for (long i = 0; i < n; i++) {
        v = (int)i ^ 5;
        d[i] = v;
    }
    return v;
}
static long hash(void) {
    long h = 0;
    for (int i = 0; i < N; i++) h = h * 31 + a[i] + b[i] * 7L;
    return h;
}
int main(void) {
    long ns[] = {0, 1, 7, 8, 9, 16, 17, 33, 100, 250};
    for (int t = 0; t < 10; t++) {
        long n = ns[t];
        for (int i = 0; i < N; i++) a[i] = i * 11 + t, b[i] = 5 * i - t;
        ramp(a, n);
        plus(b, a, n);
        from(a, b, 5, n);
        from(a + 1, a, n / 3, n);
        back(b, a, n);
        back(b, b, n);
        printf("%ld %ld %ld\n", n, last(a + 20, n), hash());
    }
    return 0;
}
