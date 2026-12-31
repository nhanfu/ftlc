#include <math.h>
double p0(double x) { return pow(x, 0.0); }
double p1(double x) { return pow(x, 1.0); }
double p2(double x) { return pow(x, 2.0); }
double pm1(double x) { return pow(x, -1.0); }
double ph(double x) { return pow(x, 0.5); }
float f2(float x) { return powf(x, 2.0f); }
float fm(float x) { return powf(x, -1.0f); }
double mixed(float x) { return pow((double)x, 2.0); }
int main(void) { return (int)(p0(1.0) + p1(2.0) + p2(3.0) + pm1(4.0) + ph(5.0) + f2(2.0f) + fm(4.0f) + mixed(1.5f)); }
