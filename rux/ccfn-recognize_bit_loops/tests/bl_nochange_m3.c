long long f(long long x) { long long n = 0; while (x >= 0) { x <<= 1; n++; } return n; }
int main(void) { return (int)f(3); }
