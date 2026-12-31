#include "big.h"
struct Big make_big(int x) {
  struct Big b;
  for (int i = 0; i < 5; i++) b.a[i] = (long)x * (i + 1);
  for (int i = 0; i < 4; i++) b.d[i] = x * 0.25 + i;
  b.tag = (char)('A' + x);
  return b;
}
struct Mixed make_mixed(double x, int y) {
  struct Mixed m; m.d1 = x * 1.5; m.d2 = x * 2.5; m.i1 = y + 3; m.i2 = y * 2; return m;
}
struct Small make_small(int x) {
  struct Small s; s.a = x * 0.5f; s.b = x * 0.25f; s.c = x * 3; return s;
}
long consume_big(struct Big b, struct Mixed m, int k, double z) {
  long s = (long)b.d[0] + b.a[4] + m.i1 + m.i2 + k + (long)z;
  for (int i = 0; i < 4; i++) s += (long)(b.d[i] * (i + 1)) + (long)m.d1 + (long)m.d2;
  return s;
}
double consume_mixed(struct Mixed m, struct Small s, struct Tiny t, int a, int b, int c, int d, int e, int f) {
  return m.d1 + m.d2 + m.i1 + m.i2 + s.a + s.b + s.c + t.a[0] + t.a[1] + a + b + c + d + e + f;
}
