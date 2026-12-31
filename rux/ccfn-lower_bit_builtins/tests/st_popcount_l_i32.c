unsigned pl(unsigned int x) { return __builtin_popcountl(x); }
int cl(unsigned x) { return __builtin_clzl(x); }
int main(void) { return (int)pl(0xf0u) + cl(3u); }
