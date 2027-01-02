/* structs by value: every register class, the stack, odd sizes, pointer calls */
struct C3 { char a, b, c; };
struct C5 { char a[5]; };
struct C7 { char a[7]; };
struct S6 { short a, b, c; };
struct I2 { int a, b; };
struct D2 { double a, b; };
struct FI { float f; int i; };
struct IF3 { float a, b; float c; };
struct L2 { long a, b; };
struct Big { long a, b, c; };
struct __attribute__((packed)) P { char a; int b; };
struct U { union { float f; int i; } u; double d; };
struct Al { _Alignas(16) long lo; long hi; };
struct N { struct I2 p; double d; };
struct BF { int x : 5; int y : 11; float z; };
struct One { float f; };
struct Dbl { double d; };
typedef long (*fnI2)(struct I2, struct D2, int);
typedef struct D2 (*fnD)(struct D2, double);
long many(long a, long b, long c, long d, struct L2 e, long f, struct I2 g, double h);
double fmany(double a, double b, double c, double d, double e, double f, double g, struct D2 x, double y, float z, struct IF3 w, double v, float u);
long onstack(struct Big a, struct C3 b, struct P p, struct Al al, long x, struct Big c);
long odd(struct C3 a, struct C5 b, struct C7 c, struct S6 d);
long mix(struct FI a, struct IF3 b, struct U u, struct N n, struct BF bf, struct One o, struct Dbl dd);
struct C3 r3(int); struct C5 r5(int); struct C7 r7(int); struct S6 r6(int); struct FI rfi(int); struct IF3 rif(int);
struct N rn(int); struct Al ral(int); struct P rp(int); struct U ru(int); struct One ro(int); struct L2 rl(long);
long apply(fnI2 f, fnD g);
long cb_i2(struct I2 a, struct D2 b, int k);
struct D2 cb_d(struct D2 a, double k);
struct Big chain(struct Big b, int n);

long many(long a, long b, long c, long d, struct L2 e, long f, struct I2 g, double h) { return a + b*2 + c*3 + d*4 + e.a*5 + e.b*6 + f*7 + g.a*8 + g.b*9 + (long)h*10; }
double fmany(double a, double b, double c, double d, double e, double f, double g, struct D2 x, double y, float z, struct IF3 w, double v, float u) { return a+b*2+c*3+d*4+e*5+f*6+g*7+x.a*8+x.b*9+y*10+z*11+w.a*12+w.b*13+w.c*14+v*15+u*16; }
long onstack(struct Big a, struct C3 b, struct P p, struct Al al, long x, struct Big c) { return a.a + a.b*2 + a.c*3 + b.a*4 + b.c*5 + p.a*6 + p.b*7 + al.lo*8 + al.hi*9 + x*10 + c.c*11; }
long odd(struct C3 a, struct C5 b, struct C7 c, struct S6 d) { long r = a.a + a.b*2 + a.c*3; for (int i=0;i<5;i++) r = r*3 + b.a[i]; for (int i=0;i<7;i++) r = r*3 + c.a[i]; return r*100 + d.a + d.b*2 + d.c*3; }
long mix(struct FI a, struct IF3 b, struct U u, struct N n, struct BF bf, struct One o, struct Dbl dd) { return (long)(a.f*2) + a.i*3 + (long)(b.a+b.b*2+b.c*3) + (long)(u.u.f*4) + (long)(u.d*5) + n.p.a*6 + n.p.b*7 + (long)(n.d*8) + bf.x*9 + bf.y*10 + (long)(bf.z*11) + (long)(o.f*12) + (long)(dd.d*13); }
struct C3 r3(int x) { struct C3 s = {x, x+1, x+2}; return s; }
struct C5 r5(int x) { struct C5 s; for (int i=0;i<5;i++) s.a[i]=x+i; return s; }
struct C7 r7(int x) { struct C7 s; for (int i=0;i<7;i++) s.a[i]=x+i; return s; }
struct S6 r6(int x) { struct S6 s = {x, x+1, x+2}; return s; }
struct FI rfi(int x) { struct FI s = {x + 0.5f, x+1}; return s; }
struct IF3 rif(int x) { struct IF3 s = {x, x+1.5f, x+2}; return s; }
struct N rn(int x) { struct N s = {{x, x+1}, x+0.25}; return s; }
struct Al ral(int x) { struct Al s = {x, x+1}; return s; }
struct P rp(int x) { struct P s = {x, x+1}; return s; }
struct U ru(int x) { struct U s; s.u.f = x + 0.5f; s.d = x + 0.25; return s; }
struct One ro(int x) { struct One s = {x + 0.5f}; return s; }
struct L2 rl(long x) { struct L2 s = {x, x * 2}; return s; }
long apply(fnI2 f, fnD g) { struct I2 a = {1,2}; struct D2 b = {3,4}; struct D2 r = g(b, 2.0); return f(a, b, 5) * 1000 + (long)(r.a * 10 + r.b); }
long cb_i2(struct I2 a, struct D2 b, int k) { return a.a + a.b*2 + (long)b.a*3 + (long)b.b*4 + k*5; }
struct D2 cb_d(struct D2 a, double k) { struct D2 r = {a.a * k, a.b * k}; return r; }
struct Big chain(struct Big b, int n) { if (n == 0) return b; struct Big c = {b.b, b.c, b.a + n}; return chain(c, n - 1); }
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>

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
    div_t q = div(47, 5); printf("%d %d\n", q.quot, q.rem);
    return 0;
}
