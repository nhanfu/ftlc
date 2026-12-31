#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdarg.h>

static int calls;
static unsigned next(void) { calls++; return 0x00f00000u; }
static int table[__builtin_clz(1) + __builtin_ctz(8) + __builtin_popcount(0xff)];
static int sum(int n, ...) {
  __builtin_va_list a, b;
  __builtin_va_start(a, n);
  __builtin_va_copy(b, a);
  int r = 0;
  while (n--) r += __builtin_va_arg(a, int);
  __builtin_va_end(a);
  r += __builtin_va_arg(b, int);
  return r;
}

int main(void) {
  volatile unsigned u = 0x00f01234u;
  volatile unsigned long long ul = 0x0123456789abcdefull;
  volatile double zero = 0.0, big = 1e308, tiny = 1e-310;
  volatile float fz = 0.0f, ftiny = 1e-40f, fneg = -2.5f;
  double nanv = zero / zero, inf = big * 10, nz = -zero;
  printf("%d %d %d %d\n", __builtin_clz(u), __builtin_ctz(u), __builtin_clzll(ul), __builtin_ctzl(ul));
  printf("%d %d\n", __builtin_clz(next()), calls);
  printf("%d %d %d\n", (int)(sizeof table / sizeof table[0]), __builtin_clzl(1ul), __builtin_popcountll(0xf0f0ull));
  unsigned char c8 = 1; unsigned short s16 = 1;
  printf("%d %d %d %d\n", __builtin_clzg(c8), __builtin_clzg(s16), __builtin_clzg((unsigned)0, 99), __builtin_ctzg(0ull, -1));
  printf("%d %d %d\n", __builtin_popcountg(u), __builtin_ffsg(u), __builtin_parityg(ul));
  printf("%d %d %d %d\n", isnan(nanv), isnan(1.0f), isinf(inf) != 0, isinf(-inf) != 0);
  printf("%d %d %d %d\n", __builtin_isinf_sign(-inf), __builtin_isinf_sign(inf), __builtin_isinf_sign(1.0), isfinite(nanv));
  printf("%d %d %d %d\n", isnormal(tiny), isnormal(ftiny), isnormal(1.0), isnormal(fz));
  printf("%d %d %d\n", signbit(nz) != 0, signbit(fneg) != 0, signbit(1.0) != 0);
  printf("%d %d %d %d %d\n", fpclassify(nanv), fpclassify(inf), fpclassify(1.0f), fpclassify(tiny), fpclassify(zero));
  printf("%d %d %d\n", isgreater(nanv, 1.0), isunordered(nanv, 1.0), islessgreater(2.0, 1.0));
  printf("%.6f %.6f %.6f %.6f\n", __builtin_sin(1.0), __builtin_atan2(1.0, 2.0), __builtin_powi(2.0, -3), __builtin_hypot(3, 4));
  int e; double ip, m = __builtin_frexp(48.0, &e), f = __builtin_modf(3.25, &ip);
  printf("%.3f %d %.3f %.1f %ld %d\n", m, e, f, ip, __builtin_lround(2.5), __builtin_ilogb(1024.0));
  char buf[64];
  __builtin_strcpy(buf, "hello");
  __builtin_strcat(buf, " world");
  printf("%s %s %d %d\n", __builtin_strchr(buf, 'w'), __builtin_strstr(buf, "lo "), (int)__builtin_strnlen(buf, 3),
         __builtin_strcasecmp("ABC", "abc"));
  __builtin_snprintf(buf, sizeof buf, "%d-%s", 42, "x");
  __builtin___memcpy_chk(buf + 8, "yz", 3, sizeof buf - 8);
  __builtin_printf("%s %s\n", buf, buf + 8);
  char *p = __builtin_malloc(16); p = __builtin_realloc(p, 32); __builtin_memset(p, 'a', 3); p[3] = 0;
  __builtin_fprintf(stdout, "%s %d %d\n", p, __builtin_atoi("12"), (int)__builtin_strtol("ff", 0, 16));
  __builtin_free(p);
  unsigned co; unsigned long long co2;
  unsigned r = __builtin_addc(u, 0xffffffffu, 1, &co);
  unsigned long long r2 = __builtin_subcll(ul, ~0ull, 1, &co2);
  printf("%u %u %llu %llu\n", r, co, r2, co2);
  printf("%d %d %d\n", __builtin_add_overflow_p(2147483647, 1, (int)0), __builtin_sub_overflow_p(u, 1, (unsigned char)0),
         __builtin_mul_overflow_p(3, 4, (short)0));
  printf("%d %d %d %d\n", __builtin_constant_p(3 + 4), __builtin_constant_p(u), __builtin_constant_p("ab"), __builtin_types_compatible_p(int, long));
  printf("%d %d %d\n", (int)sizeof(__builtin_choose_expr(1, (char)1, 2.0)), __builtin_classify_type(1.0), __builtin_classify_type(&e));
  printf("%d %s\n", __builtin_LINE(), __builtin_FUNCTION());
  printf("%d\n", sum(3, 1, 2, 3));
  __builtin_exit(0);
}
