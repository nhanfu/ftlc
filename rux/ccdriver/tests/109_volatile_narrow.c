#include <stdio.h>
int a[4] = {1, 2, 3, 4};
char c[4] = {10, 20, 30, 40};
short s[4] = {100, 200, 300, 400};
float f[3] = {1.5f, 2.5f, 3.5f};
volatile float vf = 0.5f;
static int pick(int x) { if (x > 2) __builtin_unreachable(); return x * 3; }
int main(void) {
    volatile int *p = &a[1];
    volatile char *q = &c[1];
    volatile short *r = &s[1];
    volatile float *t = &f[1];
    *p = 9; *q = 21; *r = 201; *t = 9.25f;
    vf = vf + 4.0f;
    printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
    printf("%d %d %d %d\n", c[0], c[1], c[2], c[3]);
    printf("%d %d %d %d\n", s[0], s[1], s[2], s[3]);
    printf("%g %g %g %g %g\n", f[0], f[1], f[2], (double)vf, (double)*t);
    return pick(2);
}
