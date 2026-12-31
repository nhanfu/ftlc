unsigned long long f(unsigned long long x) { unsigned long long n = 0; if (x >> 63) { do { x <<= 1; n++; } while (!(x >> 63)); } return n; }
int main(void) { return (int)f(3); }
