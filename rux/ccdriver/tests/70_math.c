#include <math.h>
#include <stdio.h>
double gx = 4.0;
double gy = 3.0;
int main(void) {
  double x = gx;
  double y = gy;
  double a = sqrt(x);
  double b = sqrt(2.0);
  double c = sin(x) + cos(x) + sin(0.0);
  double d = pow(2.0, 3.0);
  double e = fabs(-y);
  double f = floor(x + 0.5);
  double g = ceil(y - 0.5);
  double h = exp(0.0);
  double i = log(1.0);
  double j = fmod(7.0, 3.0);
  printf("%.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f\n", a, b, c, d, e, f, g, h, i, j);
  return (int)(a + b + c + d + e + f + g + h + i + j);
}
