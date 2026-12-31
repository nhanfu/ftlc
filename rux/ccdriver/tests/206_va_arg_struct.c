#include <stdio.h>
#include <stdarg.h>
struct P { int x, y; };
struct Q { double a, b, c; char tag; };
union U { long l; char c[12]; };
static struct P mk(int a) { struct P p = { a, a + 1 }; return p; }
static double f(int n, ...) {
  va_list ap, cp;
  va_start(ap, n);
  double s = 0;
  struct P p = va_arg(ap, struct P);
  struct Q q = va_arg(ap, struct Q);
  int i = va_arg(ap, int);
  va_copy(cp, ap);
  double d = va_arg(ap, double);
  union U u = va_arg(ap, union U);
  struct P r = va_arg(ap, struct P);
  const char *str = va_arg(ap, const char *);
  printf("%d %d %g %g %c %d %g %g %ld %d %d %s\n", p.x, p.y, q.a, q.c, q.tag, i, d, va_arg(cp, double), u.l, r.x, r.y, str);
  va_end(ap);
  va_end(cp);
  return s + p.x + q.b + n;
}
static int g(int n, ...) { va_list ap; va_start(ap, n); int t = 0; for (int k = 0; k < n; k++) t += __builtin_va_arg(ap, int); va_end(ap); return t; }
int main(void) {
  struct P p = { 3, 4 };
  struct Q q = { 1.5, 2.5, 3.5, 'z' };
  union U u = { 77 };
  printf("%g\n", f(6, p, q, 42, 6.25, u, mk(8), "end"));
  printf("%d\n", g(4, 1, 2, 3, 4));
  return 0;
}
