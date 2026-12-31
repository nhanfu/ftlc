long f(long n, long m) { long s = 0; for (long i = n; i < m; i++) s += (i - n) * 3; return s; }
long g(long n, int *a) { long s = 0; for (long i = n; i < n + 5; i++) s += a[i - n] + (i - n); return s; }
int main(void) { int a[5] = {1,2,3,4,5}; return (int)(f(2, 9) + g(0, a)); }
