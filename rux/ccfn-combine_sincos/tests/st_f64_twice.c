#include <math.h>
double f(double x) { return sin(x) * cos(x) + sin(x) * cos(x); }
int main(void) { return (int)f(0.5); }
