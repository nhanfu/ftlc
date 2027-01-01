int printf(const char *, ...);
float X[1000], Y[1000]; double A[1000], B[1000]; int I[1000], J[1000]; long L[1000];
__attribute__((noinline)) void fadd(float *restrict d, const float *a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] + 1.5f; }
__attribute__((noinline)) double dsum(const double *a, long n) { double s = 0; for (long i = 0; i < n; i++) s += a[i] * 2.0; return s; }
__attribute__((noinline)) void daxpy(double *y, const double *x, double k, long n) { for (long i = 0; i < n; i++) y[i] = k * x[i] + y[i]; }
__attribute__((noinline)) long isum(const int *a, long n) { long s = 0; for (long i = 0; i < n; i++) s += a[i]; return s; }
__attribute__((noinline)) int isum32(const int *a, int n) { int s = 0; for (int i = 0; i < n; i++) s += a[i]; return s; }
__attribute__((noinline)) void iadd(int *restrict d, const int *a, int n) { for (int i = 0; i < n; i++) d[i] = a[i] * 3 + 1; }
__attribute__((noinline)) long count(const int *a, long n) { long c = 0; for (long i = 0; i < n; i++) c += a[i] > 5; return c; }
__attribute__((noinline)) int imax(const int *a, long n) { int m = a[0]; for (long i = 1; i < n; i++) if (a[i] > m) m = a[i]; return m; }
__attribute__((noinline)) void sel(float *d, const float *a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] > 10.0f ? a[i] : 0.0f; }
__attribute__((noinline)) long find(const int *a, int k, long n) { for (long i = 0; i < n; i++) if (a[i] == k) return i; return -1; }
__attribute__((noinline)) void bytes(unsigned char *d, const unsigned char *a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] ^ 0x5a; }
unsigned char C[1000], D[1000];
int main(void) {
  for (int i = 0; i < 1000; i++) { X[i] = i * 0.5f; A[i] = i * 0.25; B[i] = 1000 - i; I[i] = i * 7 % 23; C[i] = i; }
  fadd(Y, X, 999);
  daxpy(B, A, 3.0, 999);
  iadd(J, I, 999);
  sel(Y, X, 999);
  bytes(D, C, 999);
  printf("%g %g %g %d %ld %d %ld %d\n", Y[100], dsum(B, 999), B[500], J[77], isum(I, 999), isum32(I, 999), count(I, 999), imax(I, 999));
  printf("%ld %d\n", find(I, 19, 999), D[998]);
  return 0;
}
