int pop(unsigned x) { return __builtin_popcount(x); }
int clz(unsigned x) { return __builtin_clz(x); }
int ctz(unsigned x) { return __builtin_ctz(x); }
unsigned bswap(unsigned x) { return __builtin_bswap32(x); }
unsigned rotl(unsigned x, int n) { return (x << n) | (x >> (32 - n)); }
unsigned long long rotl64(unsigned long long x, int n) { return (x << n) | (x >> (64 - n)); }
int main(void) { return pop(0x1234u) + clz(1u) + ctz(8u) + (int)bswap(0x11223344u) + (int)rotl(1u, 5) + (int)rotl64(2, 7); }
