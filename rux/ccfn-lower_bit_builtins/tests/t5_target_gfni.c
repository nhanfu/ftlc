__attribute__((target("gfni"))) int gfni_on(void) { return __builtin_ftl_gfni(); }
__attribute__((target("no-popcnt"))) int pop_off(unsigned x) { return __builtin_popcount(x); }
int pop_on(unsigned x) { return __builtin_popcount(x); }
int main(void) { return gfni_on() + pop_off(3u) + pop_on(5u); }
