#include <stdio.h>
#include <stdlib.h>
#include <math.h>
struct box { long double v; };
struct big { int n; long double v; };
long double g = 0.1L, table[3] = { 1, 2.5L, -3.25L };
long double twice(long double x) { return x * 2; }
struct box wrap(struct box b) { b.v += 1; return b; }
long double many(int a, long double x, double d, long double y, int b, long double z) { return a + x * 10 + d * 100 + y * 1000 + b * 10000 + z * 100000; }
typedef long double (*fn2)(long double);
long double apply(fn2 f, long double x) { return f(x); }
static void show(long double v) { double hi = (double)v; double lo = (double)(v - hi); printf("%.17g %.17g\n", hi, lo); }
int main(int argc, char **argv) {
  long double x = strtold("1.5", 0);
  long double third = 1.0L / 3;
  show(x); show(third); show(g * g); show(twice(x)); show(sqrtl(2)); show(fabsl(-third));
  struct box b = { x }; show(wrap(b).v);
  show(many(1, 2, 3, 4, 5, 6));
  fn2 f = twice; show(apply(f, third)); show(f(x)); show(apply(sqrtl, 5));
  struct big s = { 7, 3 }; s.v /= 7; s.v++; show(s.v); show(s.v--); show(s.v);
  for (int i = 0; i < 3; i++) show(table[i]);
  long sum = 0; for (long double q = 0; q < 100; q += 0.5L) sum += (long)q; printf("%ld %d %d %d\n", sum, third > 0.3L, third == 1.0L / 3, (int)sizeof(x));
  printf("%llu %lld %f\n", (unsigned long long)1e19L, (long long)-2.9L, (float)third);
  return 0;
}
