#include <stdio.h>
int main(void) {
    long long a = 1234567890123LL, b = -987654321LL;
    printf("%lld %lld %lld %lld\n", a * b, a / b, a % b, -a / 7);
    unsigned long long m = 0xFFFFFFFFFFFFFFFFull;
    printf("%llu %llu\n", m / 3, m % 1000);
    int x = 0x7fffffff;
    x = x + 0;
    printf("%d\n", (unsigned)x * 2u);
    printf("%d %d %d\n", 7 & 3, 7 | 8, 7 ^ 2);
    printf("%d %d\n", ~5, !0 + !7);
    printf("%d\n", (3 > 2) + (2 > 3) * 10);
    return 0;
}
