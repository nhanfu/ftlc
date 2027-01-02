#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include "abi.h"
#include <stdarg.h>
static int sum(int n, ...) { va_list ap; va_start(ap, n); int r = 0; while (n--) r = r * 10 + va_arg(ap, int); va_end(ap); return r; }
int main(void) {
    struct L2 l = {5, 6}; struct I2 g = {8, 9}; struct D2 x = {1.5, 2.5}; struct IF3 w = {1, 2, 3};
    printf("%ld\n", many(1, 2, 3, 4, l, 7, g, 10.5));
    printf("%g\n", fmany(1, 2, 3, 4, 5, 6, 7, x, 10, 11, w, 15, 16));
    struct Big b = {1, 2, 3}, c = {4, 5, 6}; struct C3 c3 = {1, 2, 3}; struct P p = {4, 5}; struct Al al; al.lo = 6; al.hi = 7;
    printf("%ld\n", onstack(b, c3, p, al, 8, c));
    struct C5 c5 = {{1,2,3,4,5}}; struct C7 c7 = {{1,2,3,4,5,6,7}}; struct S6 s6 = {1,2,3};
    printf("%ld\n", odd(c3, c5, c7, s6));
    struct FI fi = {1.5f, 2}; struct U u; u.u.f = 2.5f; u.d = 3.5; struct N n = {{1, 2}, 3.5}; struct BF bf = {3, 100, 1.5f}; struct One o = {2.5f}; struct Dbl dd = {3.5};
    printf("%ld\n", mix(fi, w, u, n, bf, o, dd));
    struct C3 a3 = r3(1); struct C5 a5 = r5(10); struct C7 a7 = r7(20); struct S6 a6 = r6(30);
    printf("%d %d %d | %d %d | %d %d | %d %d %d\n", a3.a, a3.b, a3.c, a5.a[0], a5.a[4], a7.a[0], a7.a[6], a6.a, a6.b, a6.c);
    struct FI afi = rfi(3); struct IF3 aif = rif(4); struct N an = rn(5); struct Al aal = ral(6); struct P ap = rp(7); struct U au = ru(8); struct One ao = ro(9); struct L2 al2 = rl(11);
    printf("%g %d | %g %g %g | %d %d %g | %ld %ld | %d %d | %g %g | %g | %ld %ld\n", afi.f, afi.i, aif.a, aif.b, aif.c, an.p.a, an.p.b, an.d, aal.lo, aal.hi, ap.a, ap.b, au.u.f, au.d, ao.f, al2.a, al2.b);
    printf("%ld %ld\n", apply(cb_i2, cb_d), apply(cb_i2, cb_d));
    fnI2 f = cb_i2; fnD h = cb_d; struct D2 hd = h(x, 3); printf("%ld %g %g\n", f(g, x, 2), hd.a, hd.b);
    struct Big ch = chain(b, 5); printf("%ld %ld %ld\n", ch.a, ch.b, ch.c);
    printf("%ld %d\n", onstack(chain(c, 2), r3(2), rp(3), ral(4), rl(5).b, b), sum(3, 1, 2, 3));
    struct in_addr ia; ia.s_addr = inet_addr("10.1.2.3"); printf("%s\n", inet_ntoa(ia));
    struct in_addr mk = inet_makeaddr(10, 5); printf("%s %u\n", inet_ntoa(mk), inet_netof(mk));
    div_t q = div(47, 5); printf("%d %d\n", q.quot, q.rem);
    { get3 a = ptr3(); getn b = ptrn(); getfi c = ptrfi(); getal d = ptral();
      struct C3 q = a(7); struct N n = b(8); struct FI fi = c(9); struct Al al = d(10);
      printf("ptr %d %d %d %d %d %.2f %.1f %d %ld %ld\n", q.a, q.c, n.p.a, n.p.b, (int)n.d, n.d, fi.f, fi.i, al.lo, al.hi); }
    { takei2 f = ptr_i2(); taked2 g = ptr_d2(); takebig h = ptr_big();
      struct I2 i = {3, 4}; struct D2 j = {5, 6}; struct Big k = {1, 2, 3};
      printf("take %ld %ld %ld\n", f(i), g(j), h(k)); }
    return 0;
}
