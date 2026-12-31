long f(long n, long m) { long s = 0; for (long i = n; i < m; i++) s += (i + 1 - n) * 2; return s; }
long g(long n, long m, int c) { long s = 0; long i = n; while (i < m) { if (c) s += i - n; else s -= (i + 2) - n; i += 3; } return s; }
int main(void) { return (int)(f(3, 12) + g(1, 20, 1) + g(2, 9, 0)); }
