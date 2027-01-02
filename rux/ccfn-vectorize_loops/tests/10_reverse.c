// loops that walk an array downwards, alone and against a forward walk, with and without overlap
#include <stdio.h>
#define N 300
static int a[N], b[N], c[N];
static long la[N], lb[N];
static unsigned char x[N], y[N];
__attribute__((noinline)) void rev(int *d, int *s, long n) { for (long i = 0; i < n; i++) d[i] = s[n - 1 - i]; }
__attribute__((noinline)) void rev_add(int *d, int *s, int *t, long n) {
    for (long i = 0; i < n; i++) d[n - 1 - i] = s[i] + t[i];
}
__attribute__((noinline)) void down(int *d, int *s, long n) { for (long i = n - 1; i >= 0; i--) d[i] = s[i] + 1; }
__attribute__((noinline)) void down_bytes(unsigned char *d, unsigned char *s, long n) {
    for (long i = n - 1; i >= 0; i--) d[i] = s[i] + 3;
}
__attribute__((noinline)) void rev64(long *d, long *s, long n) { for (long i = 0; i < n; i++) d[i] = s[n - 1 - i] * 1 + 2; }
__attribute__((noinline)) long down_sum(int *s, long n) {
    int t = 0;
    for (long i = n - 1; i >= 0; i--) t += s[i];
    return t;
}
static void fill(int t) {
    for (int i = 0; i < N; i++) {
        a[i] = i * 7 + t;
        b[i] = i * 13 - t;
        c[i] = 1000 - i;
        la[i] = i * 100001L;
        lb[i] = -i;
        x[i] = i * 5 + t;
        y[i] = 0;
    }
}
static long hash(void) {
    long h = 0;
    for (int i = 0; i < N; i++) {
        h = h * 31 + a[i];
        h = h * 31 + b[i];
        h = h * 31 + c[i];
        h = h * 31 + la[i] + lb[i];
        h = h * 31 + x[i] + y[i] * 256;
    }
    return h;
}
int main(void) {
    long ns[] = {0, 1, 5, 8, 15, 16, 17, 31, 40, 64, 97, 250};
    for (int t = 0; t < 12; t++) {
        long n = ns[t];
        fill(t);
        rev(a, b, n);
        rev(c + 3, c, n < 200 ? n : 200);
        rev(a, a, n);
        rev(b + n / 2, b, n / 2);
        rev_add(a, b, c, n);
        rev_add(b, b, c, n);
        rev_add(c + 1, c, a, n);
        down(a, b, n);
        down(b + 1, b, n);
        down(c, c + 1, n);
        down(a + 9, a, n);
        down_bytes(y, x, n);
        down_bytes(x + 5, x, n);
        down_bytes(x, x + 40, n < 200 ? n : 200);
        rev64(la, lb, n);
        rev64(lb + 2, lb, n);
        rev64(la, la, n);
        printf("%ld %ld %ld\n", n, hash(), down_sum(a, n) + down_sum(b, n));
    }
    return 0;
}
