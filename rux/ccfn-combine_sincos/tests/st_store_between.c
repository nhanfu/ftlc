#include <math.h>
double gd;
int gi;
double f(double x) { double a = sin(x); gd = 1.0; return a + cos(x); }
double h(double x) { double a = sin(x); gi = 1; return a + cos(x); }
int main(void) { return (int)(f(0.5) + h(0.5)); }
