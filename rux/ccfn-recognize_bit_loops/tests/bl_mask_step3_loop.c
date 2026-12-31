unsigned f(unsigned x) { unsigned n = 0; while ((x & 0x80000000u) == 0) { x <<= 1; n += 3; } return n; }
int main(void) { return f(3); }
