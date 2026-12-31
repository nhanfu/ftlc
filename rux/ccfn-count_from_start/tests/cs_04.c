long f(long n, long m, int c) { long s = 0; for (long i = n; i < m; i++) { if (c > 2) { s += (i - n) * (i - n); } s += i; } return s; }
long h(long n, long m) { long s = 0; long i = n; do { s += i - n; i += 2; } while (i < m); return s; }
int main(void) { return (int)(f(0, 9, 3) + h(1, 12)); }
