unsigned long long f(unsigned long long x) { unsigned n = 0; if (x) { do { x <<= 1; n++; } while (!(x >> 63)); } return n; }
int main(void) { return f(3); }
