int printf(const char *, ...);
unsigned U[64], V[64]; unsigned long long P[64], Q[64]; float X[64], Y[64]; double A[64], B[64];
__attribute__((noinline)) void f0(float *restrict p, float *restrict q, float k0, float k1, float k2, float k3, long n) {
  p[0] = ((q[0] * q[12]) + (q[13] + q[4]));
  p[1] = ((q[1] * q[13]) + (q[15] + q[5]));
  p[2] = ((q[2] * q[14]) + (q[6] + q[13]));
  p[3] = ((q[3] * q[15]) + (q[5] + q[7]));
}
__attribute__((noinline)) void f1(unsigned k0, unsigned k1, unsigned k2, unsigned k3, long n) {
  long i = 0;
  do {
    unsigned t0 = (36u + U[i + 13]);
    unsigned t1 = (U[i + 12] + 16u);
    unsigned t2 = (23u + U[i + 1]);
    unsigned t3 = (20u + U[i + 2]);
    U[i + 16] = t0;
    U[i + 17] = t1;
    U[i + 18] = t2;
    U[i + 19] = t3;
    i += 4;
  } while (i < n);
}
__attribute__((noinline)) void f2(float k0, float k1, float k2, float k3, long n) {
  X[20] = (((Y[0] / X[0]) * (Y[0] - k0)) + X[8]);
  X[21] = (X[9] + ((Y[1] / X[1]) * (Y[1] - k0)));
  X[22] = (((Y[2] / X[2]) * (Y[2] - k0)) + X[10]);
  X[23] = (X[11] + ((Y[3] / X[3]) * (Y[3] - k0)));
}
__attribute__((noinline)) void f3(double *restrict p, double *restrict q, double k0, double k1, double k2, double k3, long n) {
  double t0 = (5.5 + (q[0] + q[8]));
  double t1 = (5.5 + (q[1] + q[9]));
  p[0] = t0;
  p[1] = t1;
}
__attribute__((noinline)) void f4(unsigned long long k0, unsigned long long k1, unsigned long long k2, unsigned long long k3, long n) {
  unsigned long long t0 = (6ull | k3);
  unsigned long long t1 = (6ull | k3);
  unsigned long long t2 = (6ull | k3);
  unsigned long long t3 = (6ull | k3);
  P[16] = t0;
  P[17] = t1;
  P[18] = t2;
  P[19] = t3;
}
__attribute__((noinline)) void f5(unsigned *restrict p, unsigned *restrict q, unsigned k0, unsigned k1, unsigned k2, unsigned k3, long n) {
  q[4] = (((p[4] * p[12]) * (24u + p[3])) * p[4]);
  q[5] = (((p[1] + 32u) * (p[5] * p[13])) * p[15]);
  q[6] = (((p[2] + 14u) * (p[6] * p[14])) * p[13]);
  q[7] = (((p[0] + 9u) * (p[7] * p[15])) * p[8]);
}
int main(void) {
  for (int i = 0; i < 64; i++) { U[i] = i * 0x9e3779b9u + 1; V[i] = i * 77u ^ 0x55555555u; P[i] = i * 0x9e3779b97f4a7c15ull + 3; Q[i] = ~P[i] + i * i; X[i] = (i % 13) * 0.5f + 1; Y[i] = (i % 7) * 0.25f + 2; A[i] = i * 0.75 + 1; B[i] = (64 - i) * 0.5; }
  f0(X, Y, 3, 5, 7, 9, 8);
  f2(3, 5, 7, 9, 8);
  unsigned long long h = 0; double g = 0;
  for (int i = 0; i < 64; i++) { h = h * 31 + U[i]; h = h * 31 + V[i]; h = h * 31 + P[i]; h = h * 31 + Q[i]; g = g * 0.999 + X[i] + Y[i] * 3 + A[i] * 5 + B[i] * 7; }
  printf("%llu %.17g\n", h, g);
  return 0;
}
