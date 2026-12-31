int f(unsigned a) { unsigned x = a; return __builtin_popcount(x) + __builtin_clz(x | 1) + __builtin_ctz(x | 2); }
int main(void) { return f(40u); }
