#include <math.h>
double h(double x, double y) {
  double a = pow(x, 0.0) * y;
  double b = pow(x, 2.0) + pow(y, 1.0);
  double c = pow(x, -1.0) - pow(y, 0.0);
  return a + b + c + pow(y, 0.5);
}
int main(int argc, char **argv) { return (int)h(argc, argv[0][0]); }
