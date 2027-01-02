// static objects initialized with long double arithmetic: folded at compile time to the x87 value
#include <stdio.h>
#include <string.h>
static long double third = 1.0L / 3.0L;
static long double t[] = { 1.0L / 7, 2.0L * 3.25L + 1, 1.0L - 0x1p-70L, 1.0L + 0x1p-64L, 1.0L + 0x1.8p-64L,
                           -(5.0L / 3), 1e4000L * 1e1000L, -1.0L / 0.0L, 0x1p-16400L * 0x1p-10L, 0x1p-16445L / 3,
                           0.1L * 0.1L, 1.0L - 1.0L, 123456789.123456789L * 987654321.987654321L, 2 - 0.5L * 7 };
static int cmp[] = { 1.0L / 3 > 0.333L, 0.1L * 10 == 1.0L, 1.0L < -1.0L, 2.0L >= 4.0L / 2, 3.0L != 3 };
static int whole = (int)(2.5L * 3);
static int negative = (int)(-10.0L / 3);
static unsigned long long big = (unsigned long long)(9223372036854775807.0L * 2);
static double as_double = (double)(2.0L / 3);
static void dump(long double v) {
  unsigned char b[sizeof v];
  memcpy(b, &v, sizeof v);
  for (int i = 9; i >= 0; i--) printf("%02x", b[i]);
  printf(" %.20Lg\n", v);
}
int main(void) {
  static long double local = (1.0L + 2) / 7.0L;
  dump(third);
  dump(local);
  for (int i = 0; i < (int)(sizeof t / sizeof t[0]); i++) dump(t[i]);
  for (int i = 0; i < 5; i++) printf("%d", cmp[i]);
  printf("\n%d %d %llu %.17g\n", whole, negative, big, as_double);
  volatile long double a = 1.0L, c = 3.0L;
  dump(a / c);
  return 0;
}
