#include <stdio.h>
volatile double d = 2.5;
volatile float g = 1.25f;
static double sum(volatile double *p, volatile float *q) { return *p + *q; }
int main(void) {
    volatile double z = 0.0;
    double x = d;
    float y = g;
    z = x + y;
    printf("%.4f %.4f %.4f %.4f\n", x, (double)y, z, sum(&d, &g));
    d = -x;
    printf("%.4f %d\n", d, (int)(z * 4));
    return 0;
}
