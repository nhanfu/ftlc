int z32(unsigned x) { return __builtin_ctz(x); }
int l32(unsigned x) { return __builtin_clz(x); }
int z64(unsigned long x) { return __builtin_ctzll(x); }
int l64(unsigned long x) { return __builtin_clzll(x); }
int main(void) { return z32(8u) + l32(1u) + z64(16ul) + l64(2ul); }
