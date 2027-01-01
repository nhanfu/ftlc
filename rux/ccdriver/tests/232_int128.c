/* __int128: every operator, conversions, variadic and struct passing, random division checked against itself */
#include <stdio.h>
#include <stdarg.h>
typedef __int128 i128;
typedef unsigned __int128 u128;
static u128 g = 5;
static i128 gneg = -7;
static u128 garr[3] = {1, 2, 3};
struct P { u128 v; int k; };
static struct P gp = {9, 1};
static void show(const char *t, u128 x) { printf("%s %016llx%016llx\n", t, (unsigned long long)(x >> 64), (unsigned long long)x); }
static i128 mix(i128 a, i128 b, int c) { return c ? a * b : a - b; }
static u128 vfirst(int n, ...) { va_list ap; va_start(ap, n); u128 s = 0; for (int i = 0; i < n; i++) s = s * 10 + va_arg(ap, u128); va_end(ap); return s; }
static unsigned long long rnd(unsigned long long *s) { *s ^= *s << 13; *s ^= *s >> 7; *s ^= *s << 17; return *s; }
int main(void) {
    u128 x = 1; x <<= 100; x += g; show("shl", x);
    i128 y = gneg; y *= 1000000000000LL; show("neg", (u128)y);
    show("sdiv", (u128)(y / 3)); show("srem", (u128)(y % 11)); show("ashr", (u128)(y >> 5)); show("lshr", (u128)y >> 5);
    printf("%d %d %d %d %d\n", y < 0, (u128)y > 0, x > y, y == gneg * 1000000000000LL, !x);
    printf("%g %g %g\n", (double)x, (double)y, (double)(float)x);
    show("fd", (u128)1.5e30); show("fn", (u128)(i128)-2.5e25);
    show("mix1", (u128)mix(123456789012345LL, -98765432109876LL, 1));
    show("mix2", (u128)mix(-1, (i128)1 << 90, 0));
    u128 z = 7; ++z; z++; --z; show("inc", z); show("post", z++); show("after", z);
    z = ~z; show("not", z); z = -z; show("negz", z);
    z ^= x; z |= 12; z &= ~(u128)3; show("bits", z);
    show("cond", x ? x : 1); show("cond2", (x > 5) ? 3 : z);
    if (x) puts("truthy"); while (z) { z >>= 40; } show("zero", z);
    show("va", vfirst(3, (u128)1, x, (u128)garr[2]));
    show("arr", garr[0] + garr[1] + garr[2]); show("gp", gp.v * 3 + gp.k);
    struct P loc = {x, 2}; show("loc", loc.v);
    unsigned long long s = 88172645463325252ULL; u128 acc = 0; int bad = 0;
    for (int i = 0; i < 20000; i++) {
        u128 a = ((u128)rnd(&s) << 64 | rnd(&s)) >> (rnd(&s) % 128);
        u128 b = ((u128)rnd(&s) << 64 | rnd(&s)) >> (rnd(&s) % 128);
        if (!b) b = 1;
        u128 q = a / b, r = a % b;
        if (q * b + r != a || r >= b) bad++;
        i128 sq = (i128)a / (i128)b, sr = (i128)a % (i128)b;
        if (sq * (i128)b + sr != (i128)a) bad++;
        acc = acc * 31 + q + r + (u128)sq * 7 + (u128)sr + a * b;
    }
    printf("bad %d\n", bad); show("acc", acc);
    printf("%d\n", (int)sizeof(u128) + (int)_Alignof(u128));
    return 0;
}
