#include <math.h>
double q(double x, double y) { return pow(x, y) + pow(y, 2.0) + pow(x, -1.0); }
float r(float x) { return powf(x, 2.0f) * powf(x, -2.0f); }
int main(void) { return (int)(q(2.0, 3.0) + r(4.0f)); }
