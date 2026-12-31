#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdint.h>

static double almost(double a, double b) {
  double d = fabs(a - b);
  double s = fabs(a) + fabs(b) + 1e-12;
  return d / s;
}

int main(void) {
  double xs[] = {0.25, 0.5, 1.0, 1.5, 2.0, -0.75, 10.0};
  double acc = 0.0;
  for (int i = 0; i < 7; i++) {
    double x = xs[i];
    double v = fmod(x, 1.3) + remainder(x, 1.3) + fmin(x, 0.7) + fmax(x, -2.0);
    v += copysign(fabs(x), -x) + hypot(x, 0.5) + atan2(x, 0.5);
    int e = 0;
    double m = frexp(x, &e);
    double ip = 0;
    double fp = modf(x, &ip);
    v += ldexp(m, e) + fp + ip + ilogb(x) + logb(x) + scalbn(x, 3);
    v += sqrt(fabs(x)) + cbrt(x) + exp(x) + log(fabs(x) + 1.0);
    v += asin(fmax(-1.0, fmin(1.0, x / 2))) + acos(fmax(-1.0, fmin(1.0, x / 2)));
    v += sinh(x / 4) + cosh(x / 4) + tanh(x / 4);
    v += floor(x) + ceil(x) + round(x) + trunc(x) + nearbyint(x) + rint(x);
    v += erf(x) + erfc(x) + tgamma(fabs(x) + 1.5) + lgamma(fabs(x) + 1.5);
    v += fma(x, 1.25, 0.5) + fdim(x, 0.5) + fma(-x, x, 1.0);
    printf("%d %.6f %.6f %d %d\n", i, v, m, e, ilogb(x + 1.0));
    acc += v;
  }
  float fxs[] = {0.25f, 0.5f, 1.0f, 1.5f, 2.0f, -0.75f};
  float facc = 0.0f;
  for (int i = 0; i < 6; i++) {
    float x = fxs[i];
    float v = sinf(x) + cosf(x) + tanf(x) + expf(x) + logf(fabsf(x) + 1.0f);
    v += powf(x, 2.0f) + sqrtf(fabsf(x)) + cbrtf(x) + fabsf(x);
    v += atan2f(x, 0.5f) + tanhf(x) + roundf(x) + floorf(x) + ceilf(x);
    v += fmodf(x, 0.3f) + hypotf(x, 1.0f) + exp2f(x) + log2f(fabsf(x) + 1.0f);
    v += ldexpf(x, 2) + scalbnf(x, -1) + fmaxf(x, 0.0f) + fminf(x, 1.0f);
    printf("f%d %.6f\n", i, (double)v);
    facc += v;
  }
  double sp = 0.0 / 0.0;
  double inf = 1.0 / 0.0;
  printf("acc=%.6f facc=%.6f nan=%d inf=%d isfinite=%d sign=%d\n", acc, (double)facc,
         isnan(sp), isinf(inf), isfinite(acc), signbit(-0.0) != 0);
  union { double d; uint64_t u; } u;
  u.d = 3.141592653589793;
  uint64_t bits = u.u;
  printf("bits=%llx eps=%g min=%g max=%.17g\n", (unsigned long long)bits, DBL_EPSILON, DBL_MIN, DBL_MAX);
  printf("ulp=%g round=%g %g\n", almost(1.0, 1.0 + 1e-9), nextafter(1.0, 2.0), nearbyint(-2.5));
  return 0;
}
