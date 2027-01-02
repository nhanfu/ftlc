#include <ldouble.h>
#include <stdarg.h>

struct item { int n; long double v; };
long double table[] = { 1.0L, 2, 3.5, -4.25L };
long double g = -2, h = 0.1L, k;
struct item items[2] = { { 1, 1.5L }, { 2 } };
static long double twice(long double x) { return x + x; }
static long double sum(int n, ...) {
  va_list ap;
  va_start(ap, n);
  long double s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, long double);
  va_end(ap);
  return s;
}
int main(void) {
  long double local[3] = { 1, g, 2.5L };
  struct item one = { 3, 4 };
  int i = 0;
  long double *p = local;
  local[i++]++;
  long double old = (*p++)--;
  one.v += table[1];
  long double m = i ? twice(one.v) : 0.5;
  long double t = sum(2, local[0], 2.0L);
  k = (long double)i * h;
  return (int)(old + m + t + items[0].v + sizeof(long double) + sizeof(struct item) + _Alignof(long double));
}
