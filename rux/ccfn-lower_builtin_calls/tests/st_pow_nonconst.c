#include <math.h>
double sq(double x, int n) {
  double r = 0;
  for (int i = 0; i < n; i++) r += pow(x, 2.0) + pow(x, (double)i);
  return r;
}
double ex(double x, double e) { return pow(x, e); }
double neg_int(double x) { return pow(x, -2.0) + pow(x, 3.0); }
int main(void) { return (int)(sq(2.0, 3) + ex(3.0, 0.5) + neg_int(2.0)); }
