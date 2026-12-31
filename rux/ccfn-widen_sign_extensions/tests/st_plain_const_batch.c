#include <stdio.h>
#include <stdarg.h>

long vsum(int n, ...) {
  va_list ap;
  va_start(ap, n);
  long total = 0;
  int i;
  for (i = 0; i < n; i++) {
    int a = va_arg(ap, int);
    long b = va_arg(ap, long);
    double c = va_arg(ap, double);
    char *s = va_arg(ap, char *);
    total += (long)a + b + (long)c + (long)s[0];
  }
  va_end(ap);
  return total;
}

int main(void) {
  long r = vsum(3, 1, 2L, 1.5, "abc", 10, 20L, 2.5, "xyz", 100, 200L, 3.5, "zzz");
  printf("vsum=%ld\n", r);
  int i = 7;
  long l = 9L;
  double d = 2.5;
  char *s = "hi";
  printf("call %d %ld %.1f %s %d %d %d %d %d\n", i, l, d, s, 1, 2, 3, 4, 5);
  const char *fmt = "dyn %d %ld %.1f %s %d %d %d %d\n";
  printf(fmt, i, l, d, s, 6, 7, 8, 9);
  return (int)(r % 100);
}
