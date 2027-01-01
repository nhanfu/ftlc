/* __int128 in static storage (constant expressions folded), struct members, unary and compound operators */
#include <stdio.h>
#include <stdint.h>
typedef unsigned __int128 u128;
typedef signed __int128 s128;
static u128 big = (u128)1 << 70;
static void p(u128 x) { printf("%016llx%016llx\n", (unsigned long long)(x >> 64), (unsigned long long)x); }
static u128 (*op)(u128, u128);
static u128 addop(u128 a, u128 b) { return a + b; }
struct W { char c; u128 w; s128 s[2]; };
static struct W pass(struct W x) { x.w += 1; x.s[1] = x.s[0] * -3; return x; }
static uint64_t fold(const char *s) { u128 h = 0xcbf29ce484222325ULL; while (*s) { h ^= (unsigned char)*s++; h *= 0x100000001b3ULL; h ^= h >> 64; } return (uint64_t)h; }
int main(void) {
    p(big);
    op = addop; p(op(big, 5));
    struct W w = {1, 10, {-100, 0}};
    struct W r = pass(w); p(r.w); p((u128)r.s[1]); printf("%d %zu %zu\n", (int)sizeof(struct W), sizeof(w.s), sizeof(u128));
    u128 a[4] = {0}; int i = 0; a[i++] += 5; a[i++] = -1; a[i] = a[i - 1] + 1; p(a[0]); p(a[1]); p(a[2]); printf("%d\n", i);
    s128 m = -1; printf("%d %d %d\n", (u128)m > 5, m < 5u, (u128)5 < -1);
    p((u128)-1.5); p((s128)-123456789.9); printf("%.1f %d\n", (double)(s128)-42, (int)(s128)-42);
    printf("%llx\n", (unsigned long long)fold("hello world"));
    printf("%d %d\n", big && m, !(s128)0 || 0);
    unsigned long long x = 0xffffffffffffffffULL; p((u128)x * x);
    long y = -3; p((s128)y * y * y);
    return 0;
}
