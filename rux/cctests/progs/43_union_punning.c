#include <stdio.h>
union u { float f; unsigned int i; unsigned char b[4]; };
union d { double x; unsigned long long n; };
int main(void) {
  union u a;
  union d q;
  int k;
  a.f = 1.5f;
  printf("%08x %u %u %u %u\n", a.i, a.b[0], a.b[1], a.b[2], a.b[3]);
  a.i = 0x40490fdbu;
  printf("%.5f\n", (double)a.f);
  q.x = -2.0;
  printf("%llx\n", q.n);
  for (k = 0; k < 4; k++) a.b[k] = (unsigned char)(0x10 * (k + 1));
  printf("%08x\n", a.i);
  return 0;
}
