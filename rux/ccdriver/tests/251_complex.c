#include <stdio.h>
#include <complex.h>
#include <math.h>
static double complex mandel(double complex c) { double complex z = 0; for (int i = 0; i < 10; i++) z = z * z + c; return z; }
static float complex fm(float complex a, float complex b) { return a * b - a / b + 2.0f * a; }
struct S { double complex z; int n; };
int main(void) {
  double complex a = 1.0 + 2.0 * I, b = 3.0 - I, c;
  c = a * b; printf("%g %g\n", creal(c), cimag(c));
  c = a / b; printf("%.15g %.15g\n", creal(c), cimag(c));
  c = a + b - 1; c += a; c *= 2; c -= I; c /= b; printf("%.15g %.15g\n", creal(c), cimag(c));
  c = 5 - a; printf("%g %g %g\n", creal(c), cimag(c), creal(-a));
  printf("%d %d %d %d\n", a == b, a != b, a == a, !c);
  double r = a; int n = b; printf("%g %d %zu %zu\n", r, n, sizeof a, sizeof(float complex));
  c = mandel(-0.5 + 0.25 * I); printf("%.12g %.12g %.12g %.12g\n", creal(c), cimag(c), cabs(c), carg(a));
  float complex x = fm(1.5f + I, 2.0f - 0.5f * I); printf("%.7g %.7g\n", crealf(x), cimagf(x));
  c = csqrt(-4.0 + 0 * I); printf("%g %g\n", creal(c), cimag(c));
  c = cexp(I * 3.14159265358979); printf("%.9f %.9f\n", creal(c), cimag(c) + 1e-7);
  struct S s = {a, 3}; s.z = s.z * s.z; double complex arr[3] = {a, b, 1}; double complex sum = 0; for (int i = 0; i < 3; i++) sum += arr[i];
  printf("%g %g %g %g\n", creal(s.z), cimag(s.z), creal(sum), cimag(sum));
  c = conj(a) * a; printf("%g %g\n", creal(c), cimag(c));
  double _Complex w = a ? b : 0; printf("%g %g\n", creal(w), cimag(w));
  return 0;
}
