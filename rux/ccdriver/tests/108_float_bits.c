#include <stdio.h>
typedef unsigned long long u64;
typedef unsigned u32;
static u64 bits(double x) { union { double d; u64 u; } v; v.d = x; return v.u; }
static double from(u64 u) { union { double d; u64 u; } v; v.u = u; return v.d; }
static u32 bitsf(float x) { union { float d; u32 u; } v; v.d = x; return v.u; }
static float fromf(u32 u) { union { float d; u32 u; } v; v.u = u; return v.d; }
int main(void) {
    double a = 3.5, b = -0.25;
    for (int i = 0; i < 4; i++) {
        printf("%llx %g %x %g\n", bits(a * i + b), from(bits(b) ^ 0x8000000000000000ULL), bitsf((float)(a * i)),
               fromf(bitsf((float)b) | 0x80000000u));
        a = -a;
    }
    return (int)(from(bits(a) & 0x7fffffffffffffffULL) * 2);
}
