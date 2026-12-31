#include <stdio.h>
static int f(int x) { switch (x) { case -10 ... -5: return 1; case 0: return 2; case 5 ... 9: return 3; case 100 ... 1000000: return 4; case -2147483647 ... -100: return 5; default: return 0; } }
static int g(unsigned long x) { switch (x) { case 'a' ... 'z': return 1; case 0xfffffffffffffff0ul ... 0xfffffffffffffffful: return 2; default: return 3; } }
static int h(signed char c) { int n = 0; switch (c) { case -128 ... -1: n += 1; case 0 ... 63: n += 10; break; case 64 ... 127: n += 100; } return n; }
int main(void) {
  for (int i = -12; i <= 12; i++) printf("%d", f(i));
  printf(" %d %d %d %d %d\n", f(100), f(999999), f(1000001), f(-100000), f(-99));
  printf("%d %d %d %d\n", g('q'), g(~0ul), g(0xffffffffffffffefUL), g('A'));
  printf("%d %d %d\n", h(-3), h(3), h(100));
  return 0;
}
