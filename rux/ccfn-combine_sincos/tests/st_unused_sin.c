#include <math.h>
double f(double x) { (void)sin(x); return cos(x); }
int main(void) { return (int)f(0.5); }
