#include <stdio.h>
double id(double x) { return x; }
float half(float x) { return x / 2; }
double widen() { float f = 2.5f; return f; }
int main() {
    float f = 1.5f;
    double d = f;
    double e{f};
    float g = d * 3;
    d = g;
    printf("%.3f %.3f %.3f %.3f %.3f\n", d, e, id(f), widen(), (double)f);
    float a[3] = {f, 2.5, 7};
    printf("%.3f %.3f %.3f %d\n", half(a[0]), a[1] + d, a[2] * f, (int)(f * 3));
    unsigned long u = 3;
    double q = u;
    float r = (float)u / 8;
    long n = q * 2.5;
    printf("%.3f %.3f %ld\n", q, r, n);
    return 0;
}
