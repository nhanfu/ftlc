int printf(const char *, ...);
float X[32], Y[32], Z[32];
unsigned int U[32], V[32];
unsigned long long P[32], Q[32];
double A[16];
__attribute__((noinline)) void inplace(float k) {
  X[0] = X[0] * k + 1.5f;
  X[1] = X[1] * k + 1.5f;
  X[2] = X[2] * k + 1.5f;
  X[3] = X[3] * k + 1.5f;
}
__attribute__((noinline)) void args(float a, float b, float c, float d, float k) {
  float y0 = Y[0], y1 = Y[1], y2 = Y[2], y3 = Y[3];
  Z[0] = y0 * k + a;
  Z[1] = y1 * k + b;
  Z[2] = y2 * k + c;
  Z[3] = y3 * k + d;
}
__attribute__((noinline)) void consts(void) {
  float y0 = Y[4], y1 = Y[5], y2 = Y[6], y3 = Y[7];
  Z[4] = y0 * 0.5f - 1.0f;
  Z[5] = y1 * 0.25f - 2.0f;
  Z[6] = y2 * 2.0f - 3.0f;
  Z[7] = y3 / 4.0f - 4.0f;
}
__attribute__((noinline)) void perm(void) {
  float y0 = Y[8], y1 = Y[9], y2 = Y[10], y3 = Y[11];
  float x0 = X[8], x1 = X[9], x2 = X[10], x3 = X[11];
  Z[8] = (y3 + x0) * (x0 - 1.0f);
  Z[9] = (y2 + x1) * (x1 - 1.0f);
  Z[10] = (y1 + x2) * (x2 - 1.0f);
  Z[11] = (y0 + x3) * (x3 - 1.0f);
}
__attribute__((noinline)) float accl(int n) {
  float s0 = 0, s1 = 1, s2 = 2, s3 = 3;
  int i = 0;
  do {
    s0 += X[i] * Y[i];
    s1 += X[i + 1] * Y[i + 1];
    s2 += X[i + 2] * Y[i + 2];
    s3 += X[i + 3] * Y[i + 3];
    i += 4;
  } while (i < n);
  return s0 - s1 + s2 - s3;
}
__attribute__((noinline)) void iin(unsigned k) {
  U[0] = (U[0] ^ k) + V[0];
  U[1] = (U[1] ^ k) + V[1];
  U[2] = (U[2] ^ k) + V[2];
  U[3] = (U[3] ^ k) + V[3];
}
__attribute__((noinline)) void iperm(void) {
  unsigned a = U[4], b = U[5], c = U[6], d = U[7];
  U[4] = (b + a) * 3;
  U[5] = (c + b) * 3;
  U[6] = (d + c) * 3;
  U[7] = (a + d) * 3;
}
__attribute__((noinline)) void igather(unsigned a, unsigned b, unsigned c, unsigned d) {
  unsigned x = V[8], y = V[9], z = V[10], w = V[11];
  U[8] = ((x + a) << 7 | (x + a) >> 25) ^ 11;
  U[9] = ((y + b) << 7 | (y + b) >> 25) ^ 22;
  U[10] = ((z + c) << 7 | (z + c) >> 25) ^ 33;
  U[11] = ((w + d) << 7 | (w + d) >> 25) ^ 44;
}
__attribute__((noinline)) void lmix(unsigned long long k) {
  unsigned long long a = Q[0], b = Q[1], c = Q[2], d = Q[3];
  P[0] = (a ^ k) + ((a << 32) | (a >> 32));
  P[1] = (b ^ k) + ((b << 32) | (b >> 32));
  P[2] = (c ^ k) + ((c << 32) | (c >> 32));
  P[3] = (d ^ k) + ((d << 32) | (d >> 32));
}
__attribute__((noinline)) void lsplit(void) {
  unsigned long long a = Q[4], b = Q[5], c = Q[12], d = Q[13];
  P[4] = (a << 13 | a >> 51) ^ Q[6];
  P[5] = (b << 13 | b >> 51) ^ Q[7];
  P[8] = (c << 13 | c >> 51) ^ Q[14];
  P[9] = (d << 13 | d >> 51) ^ Q[15];
}
__attribute__((noinline)) void lsum(void) {
  double t0 = A[0] + A[1];
  double u = (A[2] * A[2] + A[3] * A[3]) + t0;
  A[15] = u;
}
int main(void) {
  for (int i = 0; i < 32; i++) {
    X[i] = i * 0.25f; Y[i] = 32 - i; U[i] = i * 0x9e3779b9u; V[i] = ~U[i] + 3 * i;
    Q[i] = i * 0x9e3779b97f4a7c15ull;
  }
  for (int i = 0; i < 16; i++) A[i] = i * 1.25;
  inplace(3.0f);
  args(1, 2, 3, 4, 0.5f);
  consts();
  perm();
  float s = accl(32);
  for (int i = 0; i < 12; i++) printf("%g %g ", X[i], Z[i]);
  printf("\n%g\n", s);
  iin(0x55aa);
  iperm();
  igather(1, 2, 3, 4);
  for (int i = 0; i < 12; i++) printf("%u ", U[i]);
  printf("\n");
  lmix(0x123456789abcdefull);
  lsplit();
  lsum();
  for (int i = 0; i < 10; i++) printf("%llu ", P[i]);
  printf("\n%g\n", A[15]);
  return 0;
}
