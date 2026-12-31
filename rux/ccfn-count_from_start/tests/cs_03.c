long f(long a, long b, long m) { long s = 0; long i = a, j = b; while (i < m) { s += (i - a) + (j - b); i++; j += 2; } return s; }
long g(long n, int *p, int k) { long t = 0; for (long i = n; i < n + 4; i++) { if (k > 0) t += p[i - n]; t += i - n; } return t; }
int main(void) { int p[4] = {1,2,3,4}; return (int)(f(1, 5, 9) + g(2, p, 1)); }
