int printf(const char *, ...);
float X[1000], Y[1000], Z[1000]; double A[1000], B[1000], C[1000]; int I[1000], J[1000];
double k0 = 2.5; float f0 = 0.75f;
__attribute__((noinline)) float fsum(const float *a, long n) { float s = 0; for (long i = 0; i < n; i++) s += a[i] * a[i]; return s; }
__attribute__((noinline)) double dot(const double *a, const double *b, long n) { double s = 0; for (long i = 0; i < n; i++) s += a[i] * b[i]; return s; }
__attribute__((noinline)) long cntgt(const double *a, long n) { long c = 0; for (long i = 0; i < n; i++) c += a[i] > 100.0; return c; }
__attribute__((noinline)) long cntif(const double *a, const double *b, long n) { long c = 0; for (long i = 0; i < n; i++) if (a[i] < b[i]) c++; return c; }
__attribute__((noinline)) void itof(float *d, const int *a, long n) { for (long i = 0; i < n; i++) d[i] = (float)a[i] * 0.5f; }
__attribute__((noinline)) void itod(double *d, const int *a, long n) { for (long i = 0; i < n; i++) d[i] = (double)a[i] + 0.25; }
__attribute__((noinline)) void ftoi(int *d, const float *a, long n) { for (long i = 0; i < n; i++) d[i] = (int)(a[i] * 3.0f); }
__attribute__((noinline)) void dtoi(int *d, const double *a, long n) { for (long i = 0; i < n; i++) d[i] = (int)(a[i] - 1.5); }
__attribute__((noinline)) void sqr(double *d, const double *a, long n) { for (long i = 0; i < n; i++) d[i] = __builtin_sqrt(a[i]); }
__attribute__((noinline)) void mm(float *d, const float *a, const float *b, long n) { for (long i = 0; i < n; i++) d[i] = (a[i] - b[i]) * (a[i] + b[i]) / f0; }
__attribute__((noinline)) void uni(double *d, const double *a, const double *k, long n) { for (long i = 0; i < n; i++) d[i] = a[i] * *k + k[1]; }
__attribute__((noinline)) void ptr(float *d, const float *a, long n) { for (const float *e = a + n; a != e; a++, d++) *d = *a * 2.0f; }
__attribute__((noinline)) void rev(double *d, const double *a, long n) { for (long i = 0; i < n; i++) d[i] = a[n - 1 - i] * 2.0; }
__attribute__((noinline)) void neg(double *d, const double *a, long n) { for (long i = 0; i < n; i++) d[i] = -a[i]; }
__attribute__((noinline)) void absd(double *d, const double *a, long n) { for (long i = 0; i < n; i++) d[i] = __builtin_fabs(a[i] - 50.0); }
__attribute__((noinline)) void offs(float *d, const float *a, long n, long k) { for (long i = 0; i < n; i++) d[i] = a[i + k] + a[k + i + 1]; }
__attribute__((noinline)) void mixk(double *d, long n, double x) { for (long i = 0; i < n; i++) d[i] = x * 3.0 + d[i]; }
__attribute__((noinline)) void smalln(double *d) { for (long i = 0; i < 12; i++) d[i] = d[i] * 1.5; }
__attribute__((noinline)) void uns(float *d, unsigned long n) { for (unsigned long i = 0; i < n; i++) d[i] = d[i] + 1.0f; }
__attribute__((noinline)) void cmin(double *d, const double *a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] < 30.0 ? a[i] : 30.0; }
int main(void) {
  for (int i = 0; i < 1000; i++) { X[i] = (i % 17) * 0.5f - 3; Y[i] = (i % 11) * 0.25f + 1; A[i] = i * 0.25 - 40; B[i] = (1000 - i) * 0.125; I[i] = i * 7 % 23 - 11; }
  printf("%g %g %ld %ld\n", fsum(X, 997), dot(A, B, 997), cntgt(A, 997), cntif(A, B, 997));
  itof(Z, I, 999); printf("%g %g\n", Z[5], Z[998]);
  itod(C, I, 999); printf("%g %g\n", C[5], C[998]);
  ftoi(J, X, 999); printf("%d %d\n", J[5], J[998]);
  dtoi(J, A, 999); printf("%d %d\n", J[5], J[998]);
  sqr(C, B, 999); printf("%g %g\n", C[5], C[998]);
  mm(Z, X, Y, 999); printf("%g %g\n", Z[5], Z[998]);
  uni(C, A, B, 999); printf("%g %g\n", C[5], C[998]);
  ptr(Z, X, 999); printf("%g %g\n", Z[5], Z[998]);
  rev(C, A, 999); printf("%g %g\n", C[5], C[998]);
  neg(C, A, 999); printf("%g %g\n", C[5], C[998]);
  absd(C, A, 999); printf("%g %g\n", C[5], C[998]);
  offs(Z, X, 900, 7); printf("%g %g\n", Z[5], Z[899]);
  mixk(C, 999, 1.25); printf("%g %g\n", C[5], C[998]);
  smalln(C); printf("%g %g\n", C[5], C[11]);
  uns(Z, 999); printf("%g %g\n", Z[5], Z[998]);
  cmin(C, A, 999); printf("%g %g\n", C[5], C[998]);
  offs(X + 1, X, 900, 0); printf("%g %g\n", X[5], X[899]);
  return 0;
}
