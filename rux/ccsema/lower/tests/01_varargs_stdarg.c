#include <stdarg.h>
int printf(const char *fmt, ...);
double sumd(int n, ...) {
  va_list ap;
  va_start(ap, n);
  double s = 0.0;
  int i;
  for (i = 0; i < n; i++) s += va_arg(ap, double);
  va_end(ap);
  return s;
}
long suml(int n, ...) {
  va_list ap;
  va_start(ap, n);
  long s = 0;
  int i;
  for (i = 0; i < n; i++) s += va_arg(ap, long);
  va_end(ap);
  return s;
}
int mix(int n, ...) {
  va_list ap, aq;
  va_start(ap, n);
  va_copy(aq, ap);
  int a = va_arg(ap, int);
  double b = va_arg(ap, double);
  char *p = va_arg(ap, char *);
  int c = va_arg(aq, int);
  va_end(ap);
  va_end(aq);
  return a + (int)b + p[0] + c;
}
int main(void) {
  double d = sumd(3, 1.5, 2.25, 3.0);
  long l = suml(2, 10L, 20L);
  int m = mix(4, 7, 2.0, "A", 5);
  printf("%d %d %ld\n", (int)(d * 4), m, l);
  return (int)(d + m + l) & 255;
}
