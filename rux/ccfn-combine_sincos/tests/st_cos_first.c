#include <math.h>
double f(double x) { double c = cos(x); double s = sin(x); return c * s; }
int main(void) { return (int)f(0.5); }
