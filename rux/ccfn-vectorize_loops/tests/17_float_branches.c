// float and double loops whose body branches on a comparison: masked moves and blends
#include <stdio.h>
#define N 400
static double a[N], b[N], c[N];
static float x[N], y[N], z[N];

__attribute__((noinline)) void only_then(double *d, double *s, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] > 0) d[i] = s[i] * 2;
}
__attribute__((noinline)) void both(double *d, double *s, double *t, long n) {
    for (long i = 0; i < n; i++) {
        if (s[i] >= t[i]) d[i] = s[i] - t[i];
        else d[i] = t[i] * 0.5;
    }
}
__attribute__((noinline)) void constants(double *d, double *s, int n) {
    for (int i = 0; i < n; i++) {
        if (s[i] < 2) d[i] = 3;
        else d[i] = -7;
    }
}
__attribute__((noinline)) void clear(double *d, int n) {
    for (int i = 0; i < n; i++) {
        d[i] = 0;
        d[i] += 5;
    }
}
__attribute__((noinline)) void in_place(double *d, int n) {
    for (int i = 0; i < n; i++)
        if (d[i] <= -1) d[i] = 0;
}
__attribute__((noinline)) void not_equal(double *d, double *s, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] != 0) d[i] = 100 / s[i];
}
__attribute__((noinline)) void equal(double *d, double *s, long n, double key) {
    for (long i = 0; i < n; i++) {
        if (s[i] == key) {
        } else
            d[i] = s[i] + key;
    }
}
__attribute__((noinline)) void chosen(double *d, double *s, double *t, int n) {
    for (int i = 0; i < n; i++) {
        double v;
        if (s[i] > 1) v = s[i] * t[i];
        else v = s[i] - t[i];
        d[i] = v;
    }
}
__attribute__((noinline)) void maybe_load(double *d, double *s, double *t, long n) {
    for (long i = 0; i < n; i++) {
        double v = 0;
        if (s[i] < 3) v = t[i];
        d[i] = v + s[i];
    }
}
__attribute__((noinline)) void limit(double *d, double *s, const double *hi, long n) {
    for (long i = 0; i < n; i++)
        if (s[i] > *hi) d[i] = *hi;
}
__attribute__((noinline)) void f_only_then(float *d, float *s, int n) {
    for (int i = 0; i < n; i++)
        if (s[i] > 0) d[i] = s[i] * 2;
}
__attribute__((noinline)) void f_both(float *d, float *s, float *t, long n) {
    for (long i = 0; i < n; i++) {
        if (s[i] < t[i]) d[i] = s[i] + t[i];
        else d[i] = s[i] * t[i];
    }
}
__attribute__((noinline)) void f_constants(float *d, float *s, int n) {
    for (int i = 0; i < n; i++) {
        if (s[i] <= 2) d[i] = 1;
        else d[i] = 0.25f;
    }
}

static double hd;
static void eat(void) {
    for (int i = 0; i < N; i++) {
        double u = a[i], v = (double)x[i];
        hd = hd * 0.999 + (u == u ? u : 7) + (v == v ? v : 9) * 3;
    }
    printf("%.17g\n", hd);
}
static void init(int t) {
    for (int i = 0; i < N; i++) {
        a[i] = i % 31;
        b[i] = (double)((i * 37 + t) % 19) - 6;
        c[i] = (double)((i * 11 + t) % 13) - 4;
        x[i] = (float)(i % 29);
        y[i] = (float)((i * 37 + t) % 19) - 6;
        z[i] = (float)((i * 11 + t) % 13) - 4;
    }
    if (t & 1) {
        b[5] = __builtin_nan("");
        b[14] = -0.0;
        c[9] = __builtin_nan("");
        y[5] = __builtin_nanf("");
        z[9] = __builtin_nanf("");
    }
}
int main(void) {
    long ns[] = {0, 1, 3, 4, 7, 8, 9, 16, 17, 33, 100, 390};
    for (int t = 0; t < 12; t++) {
        long n = ns[t];
        init(t);
        only_then(a, b, n);
        only_then(a + 1, a, n / 2);
        eat();
        both(a, b, c, n);
        eat();
        constants(a, b, (int)n);
        clear(a + 3, (int)n / 3);
        eat();
        init(t);
        in_place(b, (int)n);
        not_equal(a, b, n);
        eat();
        equal(a, c, n, 2.0);
        chosen(a + 2, b, c, (int)n);
        eat();
        maybe_load(a, b, c, n);
        eat();
        limit(a, b, c + 1, n);
        limit(a, b, a + 5, n);
        eat();
        f_only_then(x, y, (int)n);
        f_only_then(x + 1, x, (int)n / 2);
        f_both(x, y, z, n);
        eat();
        f_constants(x + 2, z, (int)n);
        eat();
    }
    return 0;
}
