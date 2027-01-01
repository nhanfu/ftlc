/* The operators on _Complex, following FTLC's runtime (rt/runtime/math.c and math_complex.c). The driver adds this
   after preprocessing, so it uses no macros. */
double fabs(double);
double fmax(double, double);
double fma(double, double, double);
double ldexp(double, int);
double copysign(double, double);
int ilogb(double);

static int __ftl_isinf(double v) { return v == v && v - v != 0; }
static int __ftl_isfinite(double v) { return v - v == 0; }
static double __ftl_inf(void) { double big = 1e308; return big * 10; }
static __ftl_cd_t __ftl_cd_mk2(double re, double im) {
  __ftl_cd_t r;
  r.re = re;
  r.im = im;
  return r;
}
static __ftl_cf_t __ftl_cf_mk2(float re, float im) {
  __ftl_cf_t r;
  r.re = re;
  r.im = im;
  return r;
}
static __ftl_cd_t __ftl_cf_wide(__ftl_cf_t z) { return __ftl_cd_mk2(z.re, z.im); }
static __ftl_cf_t __ftl_cd_narrow(__ftl_cd_t z) { return __ftl_cf_mk2((float)z.re, (float)z.im); }
static double __ftl_cd_real(__ftl_cd_t z) { return z.re; }
static int __ftl_cd_nonz(__ftl_cd_t z) { return z.re != 0 || z.im != 0; }
static int __ftl_cd_equ(__ftl_cd_t a, __ftl_cd_t b) { return a.re == b.re && a.im == b.im; }
static __ftl_cd_t __ftl_cd_add(__ftl_cd_t a, __ftl_cd_t b) { return __ftl_cd_mk2(a.re + b.re, a.im + b.im); }
static __ftl_cd_t __ftl_cd_sub(__ftl_cd_t a, __ftl_cd_t b) { return __ftl_cd_mk2(a.re - b.re, a.im - b.im); }
static __ftl_cd_t __ftl_cd_neg(__ftl_cd_t a) { return __ftl_cd_mk2(-a.re, -a.im); }
static __ftl_cd_t __ftl_cd_conj(__ftl_cd_t a) { return __ftl_cd_mk2(a.re, -a.im); }
static __ftl_cd_t __ftl_cd_addr(__ftl_cd_t z, double r) { return __ftl_cd_mk2(z.re + r, z.im); }
static __ftl_cd_t __ftl_cd_subr(__ftl_cd_t z, double r) { return __ftl_cd_mk2(z.re - r, z.im); }
static __ftl_cd_t __ftl_cd_rsub(__ftl_cd_t z, double r) { return __ftl_cd_mk2(r - z.re, -z.im); }
static __ftl_cd_t __ftl_cd_mulr(__ftl_cd_t z, double r) { return __ftl_cd_mk2(z.re * r, z.im * r); }
static __ftl_cd_t __ftl_cd_divr(__ftl_cd_t z, double r) { return __ftl_cd_mk2(z.re / r, z.im / r); }

static __ftl_cd_t __ftl_cd_mul(__ftl_cd_t z, __ftl_cd_t w) {
  double a = z.re, b = z.im, c = w.re, d = w.im, ac = a * c, bd = b * d, ad = a * d, bc = b * c;
  double x = ac - bd, y = ad + bc;
  if (x != x && y != y) {
    int ab = __ftl_isinf(a) || __ftl_isinf(b), cd = __ftl_isinf(c) || __ftl_isinf(d);
    int big = __ftl_isinf(ac) || __ftl_isinf(bd) || __ftl_isinf(ad) || __ftl_isinf(bc);
    if (ab) a = (double)copysign(__ftl_isinf(a) ? 1 : 0, a), b = (double)copysign(__ftl_isinf(b) ? 1 : 0, b);
    if (cd) c = (double)copysign(__ftl_isinf(c) ? 1 : 0, c), d = (double)copysign(__ftl_isinf(d) ? 1 : 0, d);
    if (ab || big) c = c != c ? (double)copysign(0, c) : c, d = d != d ? (double)copysign(0, d) : d;
    if (cd || big) a = a != a ? (double)copysign(0, a) : a, b = b != b ? (double)copysign(0, b) : b;
    if (ab || cd || big) x = (double)__ftl_inf() * (a * c - b * d), y = (double)__ftl_inf() * (a * d + b * c);
  }
  return __ftl_cd_mk2(x, y);
}
static __ftl_cf_t __ftl_cf_mul(__ftl_cf_t z, __ftl_cf_t w) {
  float a = z.re, b = z.im, c = w.re, d = w.im, ac = a * c, bd = b * d, ad = a * d, bc = b * c;
  float x = ac - bd, y = ad + bc;
  if (x != x && y != y) {
    int ab = __ftl_isinf(a) || __ftl_isinf(b), cd = __ftl_isinf(c) || __ftl_isinf(d);
    int big = __ftl_isinf(ac) || __ftl_isinf(bd) || __ftl_isinf(ad) || __ftl_isinf(bc);
    if (ab) a = (float)copysign(__ftl_isinf(a) ? 1 : 0, a), b = (float)copysign(__ftl_isinf(b) ? 1 : 0, b);
    if (cd) c = (float)copysign(__ftl_isinf(c) ? 1 : 0, c), d = (float)copysign(__ftl_isinf(d) ? 1 : 0, d);
    if (ab || big) c = c != c ? (float)copysign(0, c) : c, d = d != d ? (float)copysign(0, d) : d;
    if (cd || big) a = a != a ? (float)copysign(0, a) : a, b = b != b ? (float)copysign(0, b) : b;
    if (ab || cd || big) x = (float)__ftl_inf() * (a * c - b * d), y = (float)__ftl_inf() * (a * d + b * c);
  }
  return __ftl_cf_mk2(x, y);
}

static int __ftl_cdiv_in(double v) {
  double m = fabs(v);
  return m <= 0x1p250 && (m >= 0x1p-250 || m == 0);
}
static __ftl_cd_t __ftl_cdiv_slow(double a, double b, double c, double d) {
  int sw = fabs(d) > fabs(c), e = 0, k, i;
  double p = sw ? b : a, q = sw ? -a : b, g = sw ? d : c, h = sw ? -c : d, ab, cd, x[2], r, t, u, v;
  if (__ftl_cdiv_in(a) && __ftl_cdiv_in(b) && __ftl_cdiv_in(c) && __ftl_cdiv_in(d) && g != 0) {
    r = h / g;
    t = g + h * r;
    return __ftl_cd_mk2((p + q * r) / t, (q - p * r) / t);
  }
  ab = fmax(fabs(a), fabs(b));
  cd = fmax(fabs(c), fabs(d));
  if (ab >= 0x1.fffffffffffffp1022) p *= 0.5, q *= 0.5, ab *= 0.5, e = 1;
  if (cd >= 0x1.fffffffffffffp1022) g *= 0.5, h *= 0.5, cd *= 0.5, e -= 1;
  if (ab <= 0x1p-968) p *= 0x1p107, q *= 0x1p107, ab *= 0x1p107, e -= 107;
  if (cd <= 0x1p-968) g *= 0x1p107, h *= 0x1p107, cd *= 0x1p107, e += 107;
  if (ab != 0 && ab < cd * 0.25 && __ftl_isfinite(cd) && (k = ilogb(cd) - ilogb(ab) - 2) > 0)
    p = ldexp(p, k), q = ldexp(q, k), e -= k;
  r = h / g;
  t = g + h * r;
  for (i = 0; i < 2; i++) {
    u = i ? q : p;
    v = i ? -p : q;
    x[i] = fabs(r) < 0x1p-1022 ? (u + (__ftl_isinf(v / g) ? v * h / g : h * (v / g))) / t
         : v * r != 0 || v == 0 ? (u + v * r) / t : u / t + v / t * r;
  }
  if (x[0] != x[0] && x[1] != x[1]) {
    double inf = __ftl_inf();
    if (c == 0 && d == 0 && (a == a || b == b)) {
      x[0] = copysign(inf, c) * a, x[1] = copysign(inf, c) * b;
    } else if ((__ftl_isinf(a) || __ftl_isinf(b)) && __ftl_isfinite(c) && __ftl_isfinite(d)) {
      a = copysign(__ftl_isinf(a) ? 1 : 0, a), b = copysign(__ftl_isinf(b) ? 1 : 0, b);
      x[0] = inf * (a * c + b * d), x[1] = inf * (b * c - a * d);
    } else if ((__ftl_isinf(c) || __ftl_isinf(d)) && __ftl_isfinite(a) && __ftl_isfinite(b)) {
      c = copysign(__ftl_isinf(c) ? 1 : 0, c), d = copysign(__ftl_isinf(d) ? 1 : 0, d);
      x[0] = 0 * (a * c + b * d), x[1] = 0 * (b * c - a * d);
    }
  }
  return e ? __ftl_cd_mk2(ldexp(x[0], e), ldexp(x[1], e)) : __ftl_cd_mk2(x[0], x[1]);
}
static __ftl_cd_t __ftl_cd_div(__ftl_cd_t z, __ftl_cd_t w) {
  double a = z.re, b = z.im, c = w.re, d = w.im, n, x[2];
  if (__ftl_cdiv_in(a) && __ftl_cdiv_in(b) && __ftl_cdiv_in(c) && __ftl_cdiv_in(d) && (n = c * c + d * d) != 0) {
    for (int i = 0; i < 2; i++) {
      double u = i ? b : a, v = i ? -a : b, p = u * c, q = v * d, s = p + q, e = s - p, t = ((s - e) - p) + (e - q);
      x[i] = (s - ((t - fma(u, c, -p)) - fma(v, d, -q))) / n;
    }
    return __ftl_cd_mk2(x[0], x[1]);
  }
  return __ftl_cdiv_slow(a, b, c, d);
}

/* <complex.h>'s functions. A struct is not passed to a libm function as the ABI passes a complex value, so they are
   written here on the real functions. */
double hypot(double, double);
double atan2(double, double);
double sqrt(double);
double exp(double);
double log(double);
double sin(double);
double cos(double);
double sinh(double);
double cosh(double);

static double __ftl_creal(__ftl_cd_t z) { return z.re; }
static double __ftl_cimag(__ftl_cd_t z) { return z.im; }
static double __ftl_cabs(__ftl_cd_t z) { return hypot(z.re, z.im); }
static double __ftl_carg(__ftl_cd_t z) { return atan2(z.im, z.re); }
static __ftl_cd_t __ftl_cexp(__ftl_cd_t z) {
  double m = exp(z.re);
  if (z.im == 0) return __ftl_cd_mk2(m, z.im);
  return __ftl_cd_mk2(m * cos(z.im), m * sin(z.im));
}
static __ftl_cd_t __ftl_clog(__ftl_cd_t z) { return __ftl_cd_mk2(log(hypot(z.re, z.im)), atan2(z.im, z.re)); }
static __ftl_cd_t __ftl_csqrt(__ftl_cd_t z) {
  double a = z.re, b = z.im, r, t;
  if (a == 0 && b == 0) return __ftl_cd_mk2(0, b);
  r = hypot(a, b);
  if (a >= 0) {
    t = sqrt((r + a) * 0.5);
    return __ftl_cd_mk2(t, b / (2 * t));
  }
  t = sqrt((r - a) * 0.5);
  return __ftl_cd_mk2(fabs(b) / (2 * t), copysign(t, b));
}
static __ftl_cd_t __ftl_cpow(__ftl_cd_t x, __ftl_cd_t y) {
  if (x.re == 0 && x.im == 0) return __ftl_cd_mk2(y.re == 0 && y.im == 0 ? 1 : 0, 0);
  return __ftl_cexp(__ftl_cd_mul(y, __ftl_clog(x)));
}
static __ftl_cd_t __ftl_csin(__ftl_cd_t z) { return __ftl_cd_mk2(sin(z.re) * cosh(z.im), cos(z.re) * sinh(z.im)); }
static __ftl_cd_t __ftl_ccos(__ftl_cd_t z) { return __ftl_cd_mk2(cos(z.re) * cosh(z.im), -(sin(z.re) * sinh(z.im))); }
static __ftl_cd_t __ftl_ctan(__ftl_cd_t z) { return __ftl_cd_div(__ftl_csin(z), __ftl_ccos(z)); }
static __ftl_cd_t __ftl_csinh(__ftl_cd_t z) { return __ftl_cd_mk2(sinh(z.re) * cos(z.im), cosh(z.re) * sin(z.im)); }
static __ftl_cd_t __ftl_ccosh(__ftl_cd_t z) { return __ftl_cd_mk2(cosh(z.re) * cos(z.im), sinh(z.re) * sin(z.im)); }
static __ftl_cd_t __ftl_ctanh(__ftl_cd_t z) { return __ftl_cd_div(__ftl_csinh(z), __ftl_ccosh(z)); }
static float __ftl_crealf(__ftl_cf_t z) { return z.re; }
static float __ftl_cimagf(__ftl_cf_t z) { return z.im; }
static float __ftl_cabsf(__ftl_cf_t z) { return (float)hypot(z.re, z.im); }
static float __ftl_cargf(__ftl_cf_t z) { return (float)atan2(z.im, z.re); }
static __ftl_cf_t __ftl_conjf(__ftl_cf_t z) { return __ftl_cf_mk2(z.re, -z.im); }
static __ftl_cf_t __ftl_csqrtf(__ftl_cf_t z) { return __ftl_cd_narrow(__ftl_csqrt(__ftl_cf_wide(z))); }
static __ftl_cf_t __ftl_cexpf(__ftl_cf_t z) { return __ftl_cd_narrow(__ftl_cexp(__ftl_cf_wide(z))); }
static __ftl_cf_t __ftl_clogf(__ftl_cf_t z) { return __ftl_cd_narrow(__ftl_clog(__ftl_cf_wide(z))); }
