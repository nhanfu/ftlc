#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <stdarg.h>
#include <setjmp.h>
struct big { int n; long double v; int m; };
union un { long double d; long l[2]; };
static void show(long double v) { double hi = (double)v; double lo = (double)(v - hi); printf("%.17g %.17g\n", hi, lo); }
static struct big bump(struct big b) { b.n++; b.v *= 2; b.m--; return b; }
static union un mk(long double v) { union un u; u.d = v; return u; }
static long double sum(int n, ...) {
  va_list ap, cp; va_start(ap, n); va_copy(cp, ap);
  long double s = 0;
  for (int i = 0; i < n; i++) { int k = va_arg(ap, int); long double v = va_arg(ap, long double); double d = va_arg(ap, double); s += k * v + d; }
  s += va_arg(cp, int); va_end(ap); va_end(cp);
  return s;
}
static long double pick(const long double *p, int i) { return p[i]; }
static long double many(long double a, long double b, long double c, long double d, long double e, long double f, long double g, int h, long double i) { return a+2*b+3*c+4*d+5*e+6*f+7*g+8*h+9*i; }
long double ga = 1e300L, gb = -1.5e-4000L, gc = 3;
int main(void) {
  struct big b = { 1, 2.25L, 9 }; struct big c = bump(b); printf("%d %d\n", c.n, c.m); show(c.v);
  union un u = mk(1.5L); printf("%lx %lx\n", u.l[0], u.l[1] & 0xffff);
  show(sum(2, 3, 1.25L, 0.5, 4, -2.0L, 0.25));
  long double t[4] = { 1, 2, 3, 4 }; show(pick(t, 2));
  show(many(1,2,3,4,5,6,7,8,9));
  int e; show(frexpl(1234.5L, &e)); printf("%d\n", e); show(ldexpl(1.5L, 10));
  long double ip; show(modfl(-7.75L, &ip)); show(ip);
  show(floorl(-2.5L)); show(ceill(-2.5L)); show(truncl(-2.5L)); show(roundl(-2.5L)); printf("%ld %lld\n", lroundl(2.5L), llrintl(3.5L));
  show(powl(2, 0.5L)); show(sinl(1)); show(expl(1)); show(logl(10));
  printf("%d %d %d %d\n", isnan(ga - ga), isinf(ga), isfinite(ga), signbit(gb) != 0);
  printf("%d %d %d\n", isnan(0.0L / 0.0L), ga > 1e308, gb < 0);
  show(LDBL_EPSILON); show(LDBL_MAX / 2); show(LDBL_MIN);
  show(__builtin_fabsl(-gc)); show(__builtin_copysignl(2, gb)); show(__builtin_huge_vall() > LDBL_MAX); show(atanl(1) * 4);
  long double acc = 0; for (int i = 1; i <= 1000; i++) acc += 1.0L / i; show(acc);
  int x = 7; x += 2.5L; printf("%d\n", x); unsigned char uc = 200.9L; printf("%d\n", uc); _Bool bb = gc; printf("%d\n", bb);
  float fl = 1.5f; fl *= 3.0L; double dd = 2.0; dd /= 3.0L; printf("%.17g %.17g\n", fl, dd);
  long double *heap = malloc(10 * sizeof *heap); for (int i = 0; i < 10; i++) heap[i] = i * 1.1L; show(heap[9]); free(heap);
  return 0;
}
