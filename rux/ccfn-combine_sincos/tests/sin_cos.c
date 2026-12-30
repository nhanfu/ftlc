#include <math.h>
double f(double x) { return sin(x) + cos(x); }
float g(float x) { return sinf(x) * cosf(x); }
int main(void) { return (int)(f(0.5) + g(0.5f)); }
double h(double x, double y) { return sin(x) + cos(x) + sin(y) + cos(y); }
float k(float x) { return sinf(x) * cosf(x) + sinf(x) * cosf(x); }
