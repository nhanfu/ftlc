unsigned f(unsigned x) { unsigned n = 0; do { x >>= 1; n++; } while ((x & 1) == 0); return n; }
int main(void) { return f(3); }
