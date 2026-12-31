__attribute__((target("no-popcnt"))) unsigned np(unsigned x) { return __builtin_popcount(x) + __builtin_popcountll(x); }
__attribute__((target("no-popcnt"))) int nz(unsigned long x) { return __builtin_ctzll(x) + __builtin_clzl(x); }
unsigned yp(unsigned long x) { return __builtin_popcountll(x); }
int main(void) { return (int)(np(7u) + yp(9ul)) + nz(8ul); }
