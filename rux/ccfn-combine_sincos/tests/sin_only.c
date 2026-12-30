#include <math.h>
double f(double x) { return sin(x) + sin(x); }
float g(float x) { return cosf(x) + cosf(x); }
int main(void) { return (int)(f(0.5) + g(0.5f)); }
