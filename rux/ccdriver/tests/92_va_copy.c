#include <stdio.h>
#include <stdarg.h>
#include <string.h>

static int sum_ints(int n, ...) {
  va_list ap;
  va_start(ap, n);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, int);
  va_end(ap);
  return s;
}

static int sum_copy(int n, ...) {
  va_list ap, ap2;
  va_start(ap, n);
  va_copy(ap2, ap);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, int);
  for (int i = 0; i < n; i++) s += va_arg(ap2, int) * 2;
  va_end(ap2);
  va_end(ap);
  return s;
}

static int fmt_to(char *buf, size_t cap, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int n = vsnprintf(buf, cap, fmt, ap);
  va_end(ap);
  return n;
}

static int fmt_out(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int n = vprintf(fmt, ap);
  va_end(ap);
  return n;
}

int main(void) {
  printf("sum=%d copy=%d\n", sum_ints(6, 1, 2, 3, 4, 5, 6), sum_copy(4, 10, 20, 30, 40));
  char buf[64];
  int n = fmt_to(buf, sizeof buf, "%s=%d/%.2f/%ld", "x", 7, 2.5, 1234567890L);
  printf("fmt %d [%s]\n", n, buf);
  int m = fmt_out("out %d %s %.1f\n", 99, "ok", 1.5);
  printf("m=%d\n", m);
  char big[16];
  int t = fmt_to(big, 5, "%s-%d", "abcdefgh", 12);
  printf("small=%d [%s]\n", t, big);
  return 0;
}
