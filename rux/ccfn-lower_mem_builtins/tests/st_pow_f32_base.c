#include <math.h>
double one(float x) { return pow((double)x, 1.0); }
double zero(float x) { return pow((double)x, 0.0); }
float pf(float x) { return powf(x, 0.0f); }
double cf(double x) { return pow(x, 2.0f); }
float p1f(float x) { return powf(x, 1.0f); }
int main(void) { return (int)(one(1.5f) + zero(2.0f) + pf(3.0f) + cf(4.0) + p1f(5.0f)); }
