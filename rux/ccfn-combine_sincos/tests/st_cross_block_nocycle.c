#include <math.h>
double f(double x, int c) { if (c) return sin(x) + cos(x); return 0.0; }
int main(void) { return (int)f(0.5, 1); }
