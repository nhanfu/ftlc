long f(unsigned x) { long n = 0; if ((x & 4096) == 0) { do { x >>= 1; n += 5; } while ((x & 4096) == 0); } return n; }
int main(void) { return (int)f(1); }
