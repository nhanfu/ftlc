#include <math.h>
double f(double x, int n) { double s = 0; for (int i = 0; i < n; i++) { double y = x * i; s += sin(y) + cos(y); } return s; }
int main(void) { return (int)f(0.5, 3); }
