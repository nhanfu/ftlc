int has_avx2(void) { return __builtin_ftl_avx2(); }
int has_gfni(void) { return __builtin_ftl_gfni(); }
int main(void) { return has_avx2() + has_gfni(); }
