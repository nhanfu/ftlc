#include <stdio.h>
static long zc(signed char c) { unsigned char u = c; return u + 1L; }
static unsigned long zi(int x) { return (unsigned)x; }
static long si(unsigned x) { return (int)x; }
static int sw(unsigned long x) { switch (x) { case 0xfffffffffffffff0ul ... 0xfffffffffffffffful: return 2; default: return 3; } }
static int sw2(long x) { switch (x) { case 4294967295L: return 2; case -1: return 4; default: return 3; } }
static unsigned long shr(int x) { return (unsigned)x >> 3; }
static int cmpu(signed char c) { return (unsigned char)c > 100; }
static double cv(unsigned x) { return x; }
int main(void) {
  signed char c = -1; int m = -1; unsigned um = 0xffffffffu; unsigned long ul = ~0ul; long l = -1;
  unsigned char u = c;
  printf("%ld %lu %ld %d %d %lu %d %.0f\n", u + 1L, (unsigned long)(unsigned)m, (long)(int)um, sw(ul), sw2(l), (unsigned long)((unsigned)m >> 3), (unsigned char)c > 100, (double)um);
  printf("%ld %lu %ld %d %d %lu %d %.0f\n", zc(-1), zi(-1), si(0xffffffffu), sw(~0ul), sw2(-1), shr(-1), cmpu(-1), cv(0xffffffffu));
  return 0;
}
