#include <math.h>
double f(double x) { return sin(x) + pow(x, 2.0) + floor(x); }
int main(void) {
  return (int)(f(1.5) * 100.0);
}
