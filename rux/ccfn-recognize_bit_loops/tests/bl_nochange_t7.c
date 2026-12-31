long long f(long long x) { long long n = 0; if (x >= 0) { do { x <<= 1; n += 3; } while (x >= 0); } return n; }
int main(void) { return (int)f(5); }
