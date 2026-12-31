int lo(unsigned long x) { return __builtin_ctzl(x) + __builtin_clzl(x); }
int hi(unsigned long x, int k) { return k ? __builtin_popcountl(x) : __builtin_ctzl(x << 1); }
int main(void) { return lo(24ul) + hi(7ul, 1) + hi(8ul, 0); }
