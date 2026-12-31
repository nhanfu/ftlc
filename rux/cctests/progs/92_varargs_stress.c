#include <stdio.h>
#include <stdarg.h>
#include <string.h>

static long sum_ints(int n, ...) {
  va_list ap;
  va_start(ap, n);
  long s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, int);
  va_end(ap);
  return s;
}

static double sum_doubles(int n, ...) {
  va_list ap;
  va_start(ap, n);
  double s = 0.0;
  for (int i = 0; i < n; i++) s += va_arg(ap, double);
  va_end(ap);
  return s;
}

static unsigned long long sum_ulls(int n, ...) {
  va_list ap;
  va_start(ap, n);
  unsigned long long s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, unsigned long long);
  va_end(ap);
  return s;
}

static double mixed_kinds(int n, ...) {
  va_list ap;
  va_start(ap, n);
  double s = 0.0;
  for (int i = 0; i < n; i++) {
    int kind = va_arg(ap, int);
    if (kind == 0) s += va_arg(ap, int);
    else if (kind == 1) s += va_arg(ap, double);
    else if (kind == 2) s += (double)va_arg(ap, long long);
    else s += (double)va_arg(ap, unsigned);
  }
  va_end(ap);
  return s;
}

static void format_forward(char *out, int cap, const char *fmt, ...) {
  va_list ap, cp;
  va_start(ap, fmt);
  va_copy(cp, ap);
  int n = vsnprintf(out, cap, fmt, ap);
  va_end(ap);
  char extra[8];
  int m = snprintf(extra, sizeof extra, "%d", n);
  va_end(cp);
  if (m > 0 && n + m + 2 < cap) {
    out[n] = ':';
    memcpy(out + n + 1, extra, m);
    out[n + 1 + m] = 0;
  }
}

static long twice_cb(int x, ...) {
  va_list ap;
  va_start(ap, x);
  int a = va_arg(ap, int);
  double d = va_arg(ap, double);
  va_end(ap);
  return (long)x * 2 + a + (long)(d * 4.0);
}

static long call_v(long (*fn)(int, ...), int x) {
  return fn(x, 9, 1.5);
}

static void many(char *buf, int cap) {
  format_forward(buf, cap, "%d/%ld/%.2f/%llu/%s", -12, 1234567890123L, 3.14159,
                 18446744073709551615ULL, "tail");
}

int main(void) {
  printf("ints %ld %ld\n", sum_ints(4, 1, -2, 3, 40), sum_ints(9, 1, 2, 3, 4, 5, 6, 7, 8, 9));
  printf("dbl %.3f %.3f\n", sum_doubles(8, 0.5, 1.25, -2.0, 3.5, 4.0, 5.125, 6.0, 7.25),
         sum_doubles(3, 1e10, 1e-10, -1e10));
  printf("ull %llu %llu\n", sum_ulls(3, 18446744073709551615ULL, 2ULL, 3ULL),
         sum_ulls(6, 0x123456789abcdef0ULL, 0xfedcba9876543210ULL, 1ULL, 2ULL, 3ULL, 4ULL));
  printf("mixed %.4f\n", mixed_kinds(6, 0, 11, 1, 2.5, 2, 10000000000LL, 3, 4000000000U,
                                    1, -0.25, 0, -3));
  char buf[128];
  many(buf, sizeof buf);
  printf("fwd %s\n", buf);
  printf("vptr %ld %ld\n", call_v(twice_cb, 5), call_v(twice_cb, -7));
  long (*fp)(int, ...) = twice_cb;
  printf("direct %ld\n", fp(4, 2, 2.25));
  return 0;
}
