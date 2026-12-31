#include <math.h>
double f64(double a, double b, double c) { return fma(a, b, c); }
float f32(float a, float b, float c) { return fmaf(a, b, c); }
double bi(double a, double b, double c) { return __builtin_fma(a, b, c); }
float bif(float a, float b, float c) { return __builtin_fmaf(a, b, c); }
__attribute__((target("no-fma"))) double nofma(double a, double b, double c) { return fma(a, b, c); }
int main(void) { return (int)(f64(1, 2, 3) + f32(1, 2, 3) + bi(1, 2, 3) + bif(1, 2, 3) + nofma(1, 2, 3)); }
