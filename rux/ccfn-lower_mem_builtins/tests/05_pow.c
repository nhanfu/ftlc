#include <math.h>
double g(double x, float y) {
  double a = pow(x, 2.0);
  double b = pow(x, 1.0);
  double c = pow(x, 0.0);
  double d = pow(x, -1.0);
  double e = pow(x, 0.5);
  float  h = powf(y, 2.0f);
  return a + b + c + d + e + h;
}
int main(int argc, char **argv) { return (int)g(argc, argv[0][0]); }
