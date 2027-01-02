#include <stdio.h>

/* sqrtf/fabsf/sqrt/fabs with arguments read from float and double arrays */
__attribute__((noinline)) void roots(float *d, float *a) {
    for (int i = 0; i < 4; i++) d[i] = __builtin_sqrtf(a[i]);
}

__attribute__((noinline)) void mags(float *d, float *a) {
    for (int i = 0; i < 4; i++) d[i] = __builtin_fabsf(a[i] - 20.0f);
}

__attribute__((noinline)) double mixed(double *a, float x, int n) {
    return __builtin_sqrt(a[0]) + __builtin_fabs(a[1]) + __builtin_sqrtf(x) + __builtin_fabsf(x) + __builtin_sqrtf(n);
}

int main(void) {
    float a[4], d[4], e[4];
    double w[2];
    for (int i = 0; i < 4; i++) a[i] = (float)((i + 2) * (i + 2));
    w[0] = a[3] + a[3] - 1;
    w[1] = -a[0];
    roots(d, a);
    mags(e, a);
    for (int i = 0; i < 4; i++) printf("%g %g\n", d[i], e[i]);
    printf("%g\n", mixed(w, a[1], (int)a[2]));
    return 0;
}
