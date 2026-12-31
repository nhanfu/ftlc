#include <math.h>
double sinkd(double v);
float f(float x) {
    double a = (double)NAN;
    double b = (double)INFINITY;
    double c = -0.0;
    double d = (double)x * c + a;
    double e = x > 0.0f ? b : -b;
    return (float)(d + e);
}
int main(void) { return (int)f(1.0f); }
