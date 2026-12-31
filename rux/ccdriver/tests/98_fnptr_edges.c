#include <stdio.h>
#include <math.h>
#include <stdarg.h>
#include <string.h>
typedef int (*iop)(int, int);
typedef long (*vop)(int, ...);
static int add(int a, int b) { return a + b; }
static int mul(int a, int b) { return a * b; }
static int sub(int a, int b) { return a - b; }
static int (*gops[3])(int, int) = { add, mul, sub };
static iop gcur;
static iop pick(int k) { return k == 0 ? add : k == 1 ? mul : sub; }
static iop ret_var(int k) { iop f; if (k) f = mul; else f = add; return f; }
static iop ret_array(int k) { iop tab[2] = { sub, add }; return tab[k & 1]; }
static iop ret_param(iop f) { return f; }
static long vsum(int n, ...) { va_list ap; va_start(ap, n); long s = n; for (int i = 0; i < n; i++) s += va_arg(ap, int); va_end(ap); return s; }
static long vsum2(int n, ...) { (void)n; return 7; }
int main(void) {
  int s = 0;
  for (int i = 0; i < 3; i++) s += gops[i](7, 3) + pick(i)(5, 2);
  gcur = add; s += gcur(4, 5);
  gcur = (s & 1) ? mul : sub; s += gcur(6, 2);
  s += ret_var(0)(3, 4) + ret_var(1)(3, 4) + ret_array(0)(9, 5) + ret_param(sub)(8, 1);
  vop vf = vsum; s += (int)vf(4, 1, 2, 3, 4);
  vf = vsum2; s += (int)vf(1);
  double (*lf)(double) = sqrt;
  int (*pf)(const char *) = puts;
  int eq = (gops[0] == add) + (gops[1] == pick(1)) + (ret_array(1) == add) + (ret_var(0) != mul);
  double d = lf(25.0);
  int pr = pf("fnptr-edges");
  printf("%d %d %.1f eq=%d %d\n", s, pr, d, eq, gops[2](10, 4));
  return (s + pr + (int)d + eq) & 127;
}
