#include <stdio.h>
#include <stdarg.h>
static double sumd(int n, ...) {
  va_list ap;
  double s = 0;
  int i;
  va_start(ap, n);
  for (i = 0; i < n; i++) s += va_arg(ap, double);
  va_end(ap);
  return s;
}
static long mixed(const char *fmt, ...) {
  va_list ap;
  long t = 0;
  va_start(ap, fmt);
  while (*fmt) {
    if (*fmt == 'i') t += va_arg(ap, int);
    else if (*fmt == 'l') t += va_arg(ap, long);
    else if (*fmt == 'd') t += (long)va_arg(ap, double);
    fmt++;
  }
  va_end(ap);
  return t;
}
int main(void) {
  printf("%.2f\n", sumd(10, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.5));
  printf("%ld\n", mixed("iildi", 1, 2L, 3, 4.9, 5L));
  return 0;
}
