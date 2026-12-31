#include <stdio.h>
#include <stdarg.h>
static char *gfmt = "glob %d %.1f %s\n";
static char *getfmt(int k) { return k ? "ret %d %d\n" : gfmt; }
static double sumd(int n, ...) {
  va_list ap; va_start(ap, n);
  double s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, double);
  va_end(ap); return s;
}
static long sumi(int n, ...) {
  va_list ap; va_start(ap, n);
  long s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, int);
  va_end(ap); return s;
}
static double consume(int n, va_list ap) {
  double s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, double);
  return s;
}
static double wrap(int n, ...) {
  va_list ap, ap2; va_start(ap, n); va_copy(ap2, ap);
  double a = consume(n, ap);
  double b = consume(n, ap2);
  va_end(ap2); va_end(ap);
  return a + b;
}
static double mix(int ni, int nd, ...) {
  va_list ap; va_start(ap, nd);
  double s = 0;
  for (int i = 0; i < ni; i++) s += va_arg(ap, int) * 1.5;
  for (int i = 0; i < nd; i++) s += va_arg(ap, double) * 2.0;
  va_end(ap); return s;
}
static int vfmt(char *buf, size_t cap, const char *fmt, ...) {
  va_list ap; va_start(ap, fmt);
  int n = vsnprintf(buf, cap, fmt, ap);
  va_end(ap); return n;
}
int main(void) {
  double d = sumd(10, 1.0,2.0,3.0,4.0,5.0,6.0,7.0,8.0,9.0,10.5);
  long l = sumi(10, 1,2,3,4,5,6,7,8,9,10);
  double m = mix(6, 6, 1,2,3,4,5,6, 1.0,2.0,3.0,4.0,5.0,6.0);
  double w = wrap(4, 1.0, 2.0, 3.0, 4.5);
  double (*fp)(int, ...) = sumd;
  double fpr = fp(5, 1.0, 2.0, 3.0, 4.0, 5.0);
  char buf[64];
  int n = vfmt(buf, sizeof buf, "%d %.1f %s %d %d", 7, 2.5, "vs", 8, 9);
  printf("%.1f %ld %.1f %.1f %.1f %d [%s]\n", d, l, m, w, fpr, n, buf);
  int k = 3; char *f = getfmt(0);
  printf(f, k, 2.5, "ok");
  printf(getfmt(1), 4, 5);
  printf("ints %d %d %d %d %d %d %d %d %d %d\n", 1,2,3,4,5,6,7,8,9,10);
  return (int)(d + l + m + w + fpr + n) & 127;
}
