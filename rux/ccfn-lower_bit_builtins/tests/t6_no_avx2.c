__attribute__((target("no-avx2"))) int no_vec(void) { return __builtin_ftl_avx2(); }
int yes_vec(void) { return __builtin_ftl_avx2(); }
int main(void) { return no_vec() + yes_vec(); }
