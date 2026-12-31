unsigned f(unsigned x) { unsigned n = 0; while (!(x & 0x80000000u)) { x <<= 1; n++; } return n; }
int main(void) { return f(3); }
