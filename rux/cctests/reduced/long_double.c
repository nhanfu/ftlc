#include <stdio.h>
#include <stdarg.h>
static long double sq(long double x) { return x * x; }
static long double vsum(int n, ...) {
  va_list ap; va_start(ap, n);
  long double s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, long double);
  va_end(ap);
  return s;
}
int main(void) {
  long double a = 1.25L, b = sq(a) + 0.5L;
  printf("%d %.3Lf %.3Lf %.3Lf\n", (int)sizeof(long double), a, b, vsum(2, 1.5L, 2.25L));
  return (int)(b * 100) & 127;
}
