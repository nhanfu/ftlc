int f(int a) { int x = a; x <<= 2; x >>= 1; x &= 14; x |= 1; x ^= 3; return x; }
int main(void) { return f(5); }
