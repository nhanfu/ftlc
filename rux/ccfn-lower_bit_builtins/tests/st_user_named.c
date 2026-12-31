int __builtin_ctzl(unsigned x) { return x + 1; }
int use(unsigned v) { return __builtin_ctzl(v); }
int main(void) { return use(4u); }
