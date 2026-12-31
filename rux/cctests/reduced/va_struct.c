#include <stdio.h>
#include <stdarg.h>
struct S { long a; long b; double c; };
static long take(int n, ...) {
  va_list ap; va_start(ap, n);
  long s = 0;
  for (int i = 0; i < n; i++) {
    struct S x = va_arg(ap, struct S);
    s += x.a + x.b + (long)x.c;
  }
  va_end(ap);
  return s;
}
int main(void) {
  struct S x = { 1, 2, 3.5 }, y = { 10, 20, 30.5 };
  printf("%ld\n", take(2, x, y));
  return 0;
}
