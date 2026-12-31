#include <stdio.h>
#include <stdint.h>
int main() {
    int a = -7; unsigned u = 7;
    printf("%d %d %d\n", a / 2, a % 2, a >> 1);
    printf("%u %d\n", u - 8, a < u);
    printf("%d %u %d\n", -7 < 0u, -7 / 2u, (short)40000);
    char c = -1; signed char sc = 127; unsigned char uc = 255;
    sc++; uc++;
    printf("%d %d %d %d\n", c, sc, uc, c < 0);
    float f = 1; f += 3; f++; f *= 1.5; f -= 1; f /= 2;
    int i = 10; i += 2.7; i *= 1.5; i -= 0.5;
    printf("%.3f %d\n", f, i);
    double d = -2.5;
    printf("%d %d %.1f\n", (int)d, int(2.9), -d);
    long long big = 3000000000u; int trunc = (int)big;
    printf("%lld %d %lld\n", big * 2, trunc, big << 30);
    uint64_t h = 1469598103934665603ULL;
    for (const char *p = "abc"; *p; ++p) { h ^= (unsigned char)*p; h *= 1099511628211ULL; }
    printf("%llu\n", (unsigned long long)h);
    bool b = 5; int bi = b + b;
    printf("%d %d %d\n", b, bi, !b);
    int x = true ? 'a' : 0; double y = x > 0 ? x : 2.5;
    printf("%d %.1f %zu %zu\n", x, y, sizeof(x > 0 ? x : 2.5), sizeof('a'));
    switch (c) { case -1: printf("neg "); break; default: printf("other "); }
    int m = 0x7fffffff; unsigned um = m; um++;
    printf("%u %d\n", um, 1u << 31 > 0);
    return 0;
}
