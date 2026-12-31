#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
static int sum(int n, ...) {
  va_list ap;
  va_start(ap, n);
  int t = 0;
  for (int i = 0; i < n; i++) t += va_arg(ap, int);
  va_end(ap);
  return t;
}
static int first(int n, int unused, ...) {
  va_list ap, bp;
  __builtin_va_start(ap, unused);
  va_copy(bp, ap);
  long v = va_arg(bp, long);
  printf("%d %s\n", v, va_arg(ap, char *));
  return 0;
}
static void log_(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vprintf(fmt, ap);
  va_end(ap);
}
static int none(int n, ...) {
  va_list ap;
  return 0;
}
static int uninit(int n, ...) {
  va_list ap;
  return va_arg(ap, int);
}
static unsigned cmp(int n, ...) {
  va_list ap;
  va_start(ap, n);
  unsigned u = 1;
  if (va_arg(ap, int) < u) return 1;
  double d = va_arg(ap, double);
  printf("%d\n", d);
  va_end(ap);
  return 0;
}
int main(void) { log_("%d", 1); return sum(1, 2) + first(1, 2) + none(0) + uninit(1) + cmp(1); }
