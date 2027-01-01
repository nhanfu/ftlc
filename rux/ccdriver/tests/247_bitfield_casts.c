#include <stdio.h>
struct B { int a : 7; unsigned b : 5; unsigned c : 13; long long d : 40; };
static struct B gb = {3, 4, 5, 6};
int z = 0;
int main(void) {
  long long x = ~(unsigned)gb.c;
  long long y = ~(unsigned)gb.b;
  long long w = (unsigned)gb.a - 10;
  long long v = (unsigned long)gb.c - 10;
  long long u = (unsigned)(gb.c) >> z;
  long long t = -(unsigned)gb.c;
  printf("%lld %lld %lld %lld %lld %lld\n", x, y, w, v, u, t); return 0; }
