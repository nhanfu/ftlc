long a(long *p, long n) { long s = 0; for (long i = n; i > 0; i--) s += p[i]; return s; }
long b(long *p, long *q, long n) { long s = 0; for (long i = n; i >= 0; i--) s += p[i] * q[i + 1]; return s; }
long c(char *p, long n) { long s = 0; long i = n - 1; do { s += p[i] + p[i + 2]; i--; } while (i >= 0); return s; }
long d(int *p, int n) { long s = 0; long i = n; do { s += p[i]; i--; } while (i > 2); return s; }
void e(long *p, long n) { for (long i = n; i > 0; i--) p[i] = p[i - 1]; }
int main(void) { long v[8] = {1,2,3,4,5,6,7,8}, w[9] = {1,1,2,2,3,3,4,4,5}; char t[10] = "abcdefghi"; int u[6] = {1,2,3,4,5,6};
  long r = a(v, 7) + b(v, w, 7) + c(t, 6) + d(u, 5); e(v, 5); return (int)(r + v[5]) & 127; }
long g(int *p, long n) { long s = 0; long i = n; do { s += i & 0; s += p[i]; s += p[i + 1]; i--; } while (i >= 0); return s; }
