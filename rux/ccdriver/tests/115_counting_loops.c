int a(int n) { int s = 0; for (int i = 0; i < n; i++) s += 3; return s; }
long b(int n, long x) { long s = 5; for (int i = 0; i < n; i++) s -= x; return s; }
int c(int n, int k) { int s = 1, t = 0; for (int i = 2; i < n; i++) { s += k; t += 2; } return s + t; }
long d(long n) { long s = 0; for (long i = n; i != 0; i--) s += 7; return s; }
int e(unsigned n, int m, int flag) { int s = 0; for (unsigned i = 0; i < n; i++) s += flag ? m : 0; return s; }
int g(long n) { int s = 0; for (long i = 0; i < n; i++) s += 1; return s; }
int main(void) { return (a(10) + (int)b(4, 3) + c(9, 2) + (int)d(6) + e(3, 5, 1) + g(8)) & 127; }
