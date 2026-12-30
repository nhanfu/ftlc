int p32(unsigned x) { return __builtin_popcount(x); }
int p64(unsigned long x) { return __builtin_popcountll(x); }
int p32l(unsigned int x) { return __builtin_popcountl(x); }
int main(void) { return p32(0x12u) + p64(0x34ul) + p32l(0x56u); }
