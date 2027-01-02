// Loops that shift until a bit is found, which recognize_bit_loops turns into a
// count of leading or trailing zeros, over 32 and 64 bit values.
#include <stdio.h>

__attribute__((noinline)) static int top(int x) { int n = 0; while (x > -1) { x <<= 1; n++; } return n; }
__attribute__((noinline)) static int low(unsigned long x) { int n = 5; while (!(x & 1)) { x >>= 1; n++; } return n; }
__attribute__((noinline)) static int top64(long x) { int n = 0; while (x >= 0) { x <<= 1; n++; } return n; }
__attribute__((noinline)) static unsigned norm(unsigned x, int *n) {
    int k = 0;
    while (!(x & 0x80000000u)) { x <<= 1; k++; }
    *n = k;
    return x;
}

int main(int argc, char **argv) {
    static const long v[] = {1, 2, 3, 5, 64, 1000, 65535, 65536, 1L << 30, 0x7fffffffL};
    for (int i = 0; i < (int)(sizeof v / sizeof *v); i++) {
        int k;
        unsigned u = norm((unsigned)v[i], &k);
        printf("%ld %d %d %d %d %u %d\n", v[i], top((int)v[i]), low((unsigned long)v[i]), low((unsigned long)v[i] << 33),
               top64(v[i]), u, k);
    }
    printf("%d %d %d\n", top(-7), top64(-argc), low(argc * 48ul));
    return 0;
}
