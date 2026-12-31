int c1(void) { return __builtin_popcount(0xffu) + __builtin_ctz(8u); }
unsigned long c2(void) { return __builtin_ftl_mulhi_u64(1ul << 63, 4ul); }
int main(void) { return c1() + (int)c2(); }
