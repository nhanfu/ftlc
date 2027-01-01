/* __int128 for the port: the driver puts this text ahead of a preprocessed unit that uses the type, and ccast turns the
   operators on it into calls of these functions (ccast/expr.rux, "__int128"). A value is two 64-bit halves, as in
   FTLC's runtime (rt/runtime/x87_bits.c), whose algorithms these follow. */
struct __ftl_u128 { _Alignas(16) unsigned long lo; unsigned long hi; };
struct __ftl_i128 { _Alignas(16) unsigned long lo; unsigned long hi; };
typedef struct __ftl_i128 __int128_t;
typedef struct __ftl_u128 __uint128_t;

static struct __ftl_u128 __ftl_u128_mk(unsigned long lo, unsigned long hi) {
  struct __ftl_u128 r;
  r.lo = lo;
  r.hi = hi;
  return r;
}
static struct __ftl_u128 __ftl_u128_id(struct __ftl_u128 a) { return a; }
static struct __ftl_u128 __ftl_u128_s(long x) { return __ftl_u128_mk((unsigned long)x, x < 0 ? ~0UL : 0); }
static struct __ftl_u128 __ftl_u128_u(unsigned long x) { return __ftl_u128_mk(x, 0); }
static unsigned long __ftl_u128_lo(struct __ftl_u128 a) { return a.lo; }
static int __ftl_u128_nz(struct __ftl_u128 a) { return (a.lo | a.hi) != 0; }
static struct __ftl_u128 __ftl_u128_add(struct __ftl_u128 a, struct __ftl_u128 b) {
  unsigned long lo = a.lo + b.lo;
  return __ftl_u128_mk(lo, a.hi + b.hi + (lo < a.lo));
}
static struct __ftl_u128 __ftl_u128_sub(struct __ftl_u128 a, struct __ftl_u128 b) {
  return __ftl_u128_mk(a.lo - b.lo, a.hi - b.hi - (a.lo < b.lo));
}
static unsigned long __ftl_mulhi(unsigned long a, unsigned long b) {
  unsigned long al = a & 0xffffffffUL, ah = a >> 32, bl = b & 0xffffffffUL, bh = b >> 32;
  unsigned long m1 = ah * bl + ((al * bl) >> 32);
  unsigned long m2 = al * bh + (m1 & 0xffffffffUL);
  return ah * bh + (m1 >> 32) + (m2 >> 32);
}
static struct __ftl_u128 __ftl_u128_mul(struct __ftl_u128 a, struct __ftl_u128 b) {
  return __ftl_u128_mk(a.lo * b.lo, __ftl_mulhi(a.lo, b.lo) + a.lo * b.hi + a.hi * b.lo);
}
static struct __ftl_u128 __ftl_u128_and(struct __ftl_u128 a, struct __ftl_u128 b) { return __ftl_u128_mk(a.lo & b.lo, a.hi & b.hi); }
static struct __ftl_u128 __ftl_u128_or(struct __ftl_u128 a, struct __ftl_u128 b) { return __ftl_u128_mk(a.lo | b.lo, a.hi | b.hi); }
static struct __ftl_u128 __ftl_u128_xor(struct __ftl_u128 a, struct __ftl_u128 b) { return __ftl_u128_mk(a.lo ^ b.lo, a.hi ^ b.hi); }
static struct __ftl_u128 __ftl_u128_not(struct __ftl_u128 a) { return __ftl_u128_mk(~a.lo, ~a.hi); }
static struct __ftl_u128 __ftl_u128_neg(struct __ftl_u128 a) { return __ftl_u128_sub(__ftl_u128_mk(0, 0), a); }
static struct __ftl_u128 __ftl_u128_shl(struct __ftl_u128 a, int s) {
  s &= 127;
  if (s == 0) return a;
  if (s >= 64) return __ftl_u128_mk(0, a.lo << (s - 64));
  return __ftl_u128_mk(a.lo << s, (a.hi << s) | (a.lo >> (64 - s)));
}
static struct __ftl_u128 __ftl_u128_lshr(struct __ftl_u128 a, int s) {
  s &= 127;
  if (s == 0) return a;
  if (s >= 64) return __ftl_u128_mk(a.hi >> (s - 64), 0);
  return __ftl_u128_mk((a.lo >> s) | (a.hi << (64 - s)), a.hi >> s);
}
static struct __ftl_u128 __ftl_u128_ashr(struct __ftl_u128 a, int s) {
  s &= 127;
  if (s == 0) return a;
  long h = (long)a.hi;
  if (s >= 64) return __ftl_u128_mk((unsigned long)(h >> (s - 64)), (unsigned long)(h >> 63));
  return __ftl_u128_mk((a.lo >> s) | (a.hi << (64 - s)), (unsigned long)(h >> s));
}
static int __ftl_u128_ucmp(struct __ftl_u128 a, struct __ftl_u128 b) {
  if (a.hi != b.hi) return a.hi < b.hi ? -1 : 1;
  if (a.lo != b.lo) return a.lo < b.lo ? -1 : 1;
  return 0;
}
static int __ftl_u128_scmp(struct __ftl_u128 a, struct __ftl_u128 b) {
  if (a.hi != b.hi) return (long)a.hi < (long)b.hi ? -1 : 1;
  if (a.lo != b.lo) return a.lo < b.lo ? -1 : 1;
  return 0;
}
/* (u1:u0) / v with u1 < v */
static unsigned long __ftl_divlu(unsigned long u1, unsigned long u0, unsigned long v, unsigned long *r) {
  const unsigned long b = 1UL << 32, mask = b - 1;
  int s = __builtin_clzll(v);
  v <<= s;
  unsigned long vn1 = v >> 32, vn0 = v & mask;
  unsigned long un32 = s ? (u1 << s) | (u0 >> (64 - s)) : u1, un10 = u0 << s;
  unsigned long un1 = un10 >> 32, un0 = un10 & mask;
  unsigned long q1 = un32 / vn1, rhat = un32 - q1 * vn1;
  while (q1 >= b || q1 * vn0 > b * rhat + un1) {
    q1--;
    rhat += vn1;
    if (rhat >= b) break;
  }
  unsigned long un21 = un32 * b + un1 - q1 * v;
  unsigned long q0 = un21 / vn1;
  rhat = un21 - q0 * vn1;
  while (q0 >= b || q0 * vn0 > b * rhat + un0) {
    q0--;
    rhat += vn1;
    if (rhat >= b) break;
  }
  *r = (un21 * b + un0 - q0 * v) >> s;
  return q1 * b + q0;
}
static struct __ftl_u128 __ftl_u128_divmod(struct __ftl_u128 a, struct __ftl_u128 b, struct __ftl_u128 *rem) {
  if (a.hi == 0 && b.hi == 0) {
    *rem = __ftl_u128_mk(a.lo % b.lo, 0);
    return __ftl_u128_mk(a.lo / b.lo, 0);
  }
  if (b.hi == 0) {
    unsigned long qh = 0, u1 = a.hi, r;
    if (u1 >= b.lo) {
      qh = u1 / b.lo;
      u1 %= b.lo;
    }
    unsigned long ql = __ftl_divlu(u1, a.lo, b.lo, &r);
    *rem = __ftl_u128_mk(r, 0);
    return __ftl_u128_mk(ql, qh);
  }
  int n = __builtin_clzll(b.hi);
  unsigned long r1;
  unsigned long q = __ftl_divlu(a.hi >> 1, a.lo >> 1 | a.hi << 63, __ftl_u128_shl(b, n).hi, &r1) >> (63 - n);
  if (q) q--;
  struct __ftl_u128 r = __ftl_u128_sub(a, __ftl_u128_mul(__ftl_u128_mk(q, 0), b));
  if (__ftl_u128_ucmp(r, b) >= 0) {
    q++;
    r = __ftl_u128_sub(r, b);
  }
  *rem = r;
  return __ftl_u128_mk(q, 0);
}
static struct __ftl_u128 __ftl_u128_udiv(struct __ftl_u128 a, struct __ftl_u128 b) {
  struct __ftl_u128 r;
  return __ftl_u128_divmod(a, b, &r);
}
static struct __ftl_u128 __ftl_u128_urem(struct __ftl_u128 a, struct __ftl_u128 b) {
  struct __ftl_u128 r;
  __ftl_u128_divmod(a, b, &r);
  return r;
}
static struct __ftl_u128 __ftl_u128_sdiv(struct __ftl_u128 a, struct __ftl_u128 b) {
  int na = (long)a.hi < 0, nb = (long)b.hi < 0;
  struct __ftl_u128 r;
  struct __ftl_u128 q = __ftl_u128_divmod(na ? __ftl_u128_neg(a) : a, nb ? __ftl_u128_neg(b) : b, &r);
  return na != nb ? __ftl_u128_neg(q) : q;
}
static struct __ftl_u128 __ftl_u128_srem(struct __ftl_u128 a, struct __ftl_u128 b) {
  int na = (long)a.hi < 0, nb = (long)b.hi < 0;
  struct __ftl_u128 r;
  __ftl_u128_divmod(na ? __ftl_u128_neg(a) : a, nb ? __ftl_u128_neg(b) : b, &r);
  return na ? __ftl_u128_neg(r) : r;
}
static long __ftl_u128_top(struct __ftl_u128 a, int sgn, int *scale) {
  int neg = sgn && (long)a.hi < 0;
  if (neg) a = __ftl_u128_neg(a);
  unsigned long top = a.lo;
  *scale = 0;
  if (a.hi) {
    int n = __builtin_clzll(a.hi);
    top = n ? a.hi << n | a.lo >> (64 - n) : a.hi;
    top |= (n ? a.lo << n : a.lo) != 0;
    *scale = 64 - n;
  }
  if (top >> 63) {
    top = top >> 1 | (top & 1);
    ++*scale;
  }
  return neg ? -(long)top : (long)top;
}
static double __ftl_u128_to_f64(struct __ftl_u128 a, int sgn) {
  int k;
  double d = (double)__ftl_u128_top(a, sgn, &k);
  union { unsigned long u; double d; } p;
  p.u = (unsigned long)(1023 + k) << 52;
  return d * p.d;
}
static float __ftl_u128_to_f32(struct __ftl_u128 a, int sgn) {
  int k;
  float f = (float)__ftl_u128_top(a, sgn, &k);
  union { unsigned u; float f; } p;
  p.u = (unsigned)(127 + k) << 23;
  return f * p.f;
}
static struct __ftl_u128 __ftl_u128_from_f64(double d, int sgn) {
  int neg = d < 0;
  if (neg) d = -d;
  unsigned long h = (unsigned long)(d / 18446744073709551616.0);
  struct __ftl_u128 r = __ftl_u128_mk((unsigned long)(d - (double)h * 18446744073709551616.0), h);
  return neg ? __ftl_u128_neg(r) : r;
}
/* ++x and x++ on an object: step is 1 or -1 */
static struct __ftl_u128 __ftl_u128_preinc(struct __ftl_u128 *p, long step) {
  *p = __ftl_u128_add(*p, __ftl_u128_s(step));
  return *p;
}
static struct __ftl_u128 __ftl_u128_postinc(struct __ftl_u128 *p, long step) {
  struct __ftl_u128 old = *p;
  *p = __ftl_u128_add(old, __ftl_u128_s(step));
  return old;
}
