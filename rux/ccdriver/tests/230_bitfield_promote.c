/* a bit-field narrower than int promotes to int in ?:, switch and unary plus */
#include <stdio.h>
struct B { int a : 7; unsigned b : 5; unsigned c : 13; unsigned d : 32; long long e : 40; };
static struct B gb = {-3, 4, 5, 6, -7};
int main(void) {
    int pick = gb.a < 0;
    long long x = pick ? gb.b : -1;
    long long y = pick ? -1 : gb.c;
    long long z = !pick ? gb.d : -1;
    printf("%lld %lld %lld\n", x, y, z);
    printf("%d %d %d\n", (pick ? gb.b : 0) - 5 < 0, +gb.c - 6 < 0, (long long)(+gb.e) < 0);
    switch (gb.b) {
    case -1: puts("neg"); break;
    case 4: puts("four"); break;
    default: puts("other"); break;
    }
    return 0;
}
