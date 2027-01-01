int printf(const char *, ...);
float X[64], Y[64], W[64];
__attribute__((noinline)) float accp(const float *x, const float *y, long n) {
  float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
  const float *e = x + n;
  do {
    s0 += x[0] * y[0];
    s1 += x[1] * y[1];
    s2 += x[2] * y[2];
    s3 += x[3] * y[3];
    x += 4;
    y += 4;
  } while (x != e);
  return s0 - s1 + s2 - s3;
}
__attribute__((noinline)) float accm(const float *x, long n) {
  float s0 = 1, s1 = 1, s2 = 1, s3 = 1;
  long i = 0;
  do {
    s0 -= x[i] * 0.125f;
    s1 -= x[i + 1] * 0.125f;
    s2 -= x[i + 2] * 0.125f;
    s3 -= x[i + 3] * 0.125f;
    i += 4;
  } while (i < n);
  return s0 + s1 * 2 + s2 * 3 + s3 * 4;
}
__attribute__((noinline)) float acck(const float *x, long n, float k) {
  float s0 = k, s1 = k, s2 = k, s3 = k;
  long i = 0;
  float t0, t1, t2, t3;
  do {
    t0 = s0 = s0 + x[i] * x[i];
    t1 = s1 = s1 + x[i + 1] * x[i + 1];
    t2 = s2 = s2 + x[i + 2] * x[i + 2];
    t3 = s3 = s3 + x[i + 3] * x[i + 3];
    W[i] = t0; W[i + 1] = t1; W[i + 2] = t2; W[i + 3] = t3;
    i += 4;
  } while (i < n);
  return t0 + t1 + t2 + t3 + s0;
}
__attribute__((noinline)) void saxpy4(float *restrict d, const float *x, float k, long n) {
  for (long i = 0; i < n; i += 4) {
    float a = x[i], b = x[i + 1], c = x[i + 2], e = x[i + 3];
    d[i] = a * k + d[i];
    d[i + 1] = b * k + 1.0f;
    d[i + 2] = c * k + 2.0f;
    d[i + 3] = e * k + d[i + 3];
  }
}
__attribute__((noinline)) void rev(float *d, const float *x) {
  float a = x[0], b = x[1], c = x[2], e = x[3];
  d[0] = e + a;
  d[1] = c + b;
  d[2] = b + c;
  d[3] = a + e;
}
int main(void) {
  for (int i = 0; i < 64; i++) { X[i] = i * 0.25f; Y[i] = 64 - i; }
  printf("%g %g %g\n", accp(X, Y, 64), accm(X, 32), acck(X, 16, 0.5f));
  saxpy4(W + 16, X, 1.5f, 16);
  rev(W + 40, X + 5);
  for (int i = 0; i < 48; i++) printf("%g ", W[i]);
  printf("\n");
  return 0;
}
