#include <stdio.h>
#include <math.h>
#include <stdlib.h>
static double d(double x, double y) { return sqrt(x) + fabs(y) * 10 + copysign(x, y) * 100; }
static float f(float x, float y) { return sqrtf(x) + fabsf(y) * 10 + copysignf(x, y) * 100; }
int main(void) {
  volatile double a = 2.0, b = -3.5, z = -0.0, inf = HUGE_VAL;
  volatile float c = 5.0f, e = -1.25f;
  printf("%.12f %.12f %.12f\n", d(a, b), d(a, -b), d(inf, z));
  printf("%.7f %.7f\n", f(c, e), f(c, -e));
  printf("%.1f %.1f %d\n", fabs(z), copysign(1.0, z), signbit(fabs(z)) != 0);
  double s = 0;
  for (int i = 0; i < 1000; i++) s += sqrt((double)i) + fabs((double)(500 - i));
  printf("%.9f\n", s);
  return 0;
}
