#include <stdio.h>
int main(void) {
    double d = -3.99;
    int i = (int)d;
    unsigned u = (unsigned)(int)-1;
    float f = (float)16777217;
    long long big = (long long)1e18;
    printf("%d %u %g %lld\n", i, u, (double)f, big);
    unsigned char c = (unsigned char)300;
    signed char sc = (signed char)200;
    printf("%d %d\n", c, sc);
    double h = 2.5;
    printf("%d %d %d\n", (int)h, (int)-h, (int)(h * 2));
    int a = -7;
    printf("%d %d %d %d\n", a / 2, a % 3, -a % 3, a >> 1);
    unsigned x = 0xF0000000u;
    printf("%u %u\n", x >> 4, x / 16);
    return 0;
}
