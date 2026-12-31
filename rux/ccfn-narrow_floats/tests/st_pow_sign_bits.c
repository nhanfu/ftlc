#include <math.h>
double f(double x, double y) { return pow(x, 2.0) + y; }
int main(int argc, char **argv) { return (int)f(argc, argv[0][0]); }
