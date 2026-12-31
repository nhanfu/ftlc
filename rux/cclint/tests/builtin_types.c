#include <stdio.h>
#include <string.h>
int main(void) {
  unsigned u = 5; int i = -1; long l = 3; char buf[8];
  printf("%ld %d\n", __builtin_popcount(u), __builtin_strlen("x"));
  printf("%s %s %s\n", __builtin_clz(u), __builtin_bswap64(l), __builtin_expect(l, 0));
  printf("%s %s %s\n", __builtin_sqrt(2.0), __builtin_sqrtf(2.0f), __builtin_fabs(1.0));
  printf("%s %s\n", __builtin_ffsll(1), __builtin_abs(i));
  printf("%f %f\n", __builtin_huge_val(), __builtin_nanf(""));
  if (__builtin_expect(i, 0) < u) return 1;
  if (__builtin_popcount(u) < u) return 2;
  if (__builtin_strlen(buf) < i) return 3;
  int r;
  if (__builtin_add_overflow(i, 1, &r)) return r;
  int x;
  __builtin_memcpy(buf, "abc", 4);
  __builtin_memset(&x, 0, sizeof x);
  if (__builtin_isnan(1.0)) __builtin_unreachable();
  __builtin_unreachable();
  printf("dead\n");
  return x;
}
int f(int a) { switch (a) { case 0: __builtin_trap(); case 1: __builtin_abort(); case 2: __builtin_exit(1); case 3: return 1; } }
int g(int n) { while (1) { if (n) __builtin_unreachable(); n++; } }
