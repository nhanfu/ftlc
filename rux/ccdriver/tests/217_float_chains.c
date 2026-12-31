#include <stdio.h>
#include <math.h>
typedef struct { double x, y, z; float f; } V;
static double id(double x) { return x; }
static float idf(float x) { return x; }
static double many(double a, double b, double c, double d, double e, double f, double g, double h, double i, double j) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j;
}
int main(void) {
    V v = {1.5, -2.25, 3.0, 0.5f};
    double acc = 0;
    float facc = 1.0f;
    for (int n = 0; n < 50; n++) {
        double a = v.x + n, b = v.y * a, c = a - b, d = c * c, e = d / (a + 1.0), f = e + a, g = f * 0.5, h = g - c,
               i = h + d, j = i * 0.001, k = j + e, l = k - f;
        double m = many(a, b, c, d, e, f, g, h, i, j);
        double p = id(l) + a * b + m * 0.0001;
        float q = idf((float)p) + v.f * (float)c;
        facc = facc * 0.99f + q * 0.001f;
        acc += p + l + k + a + (double)q;
        if (p > 0.0) acc += sqrt(fabs(p));
        else acc -= fmin(a, b) + fmax(c, d) * 0.001;
        v.x = a * 0.5 + j * 0.01;
        v.z += l * 1e-6;
    }
    printf("%.10f %.6f %.10f %.10f\n", acc, facc, v.x, v.z);
    return 0;
}
