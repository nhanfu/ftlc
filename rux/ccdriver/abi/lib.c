#include "abi.h"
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
static long one_i2(struct I2 a) { return a.a * 10 + a.b; }
static long one_d2(struct D2 a) { return (long)(a.a * 100 + a.b); }
static long one_big(struct Big a) { return a.a * 100 + a.b * 10 + a.c; }
get3 ptr3(void) { return r3; }
getn ptrn(void) { return rn; }
getfi ptrfi(void) { return rfi; }
getal ptral(void) { return ral; }
takei2 ptr_i2(void) { return one_i2; }
taked2 ptr_d2(void) { return one_d2; }
takebig ptr_big(void) { return one_big; }
