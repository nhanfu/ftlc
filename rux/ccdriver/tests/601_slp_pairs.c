int printf(const char *, ...);
double A[16], B[16], D[4];
float FA[32], FB[32], FD[4];
__attribute__((noinline)) void add2(void) {
  D[0] = A[0] + B[0];
  D[1] = A[1] + B[1];
}
__attribute__((noinline)) void mix(double k) {
  D[2] = A[0] * k - A[2];
  D[3] = A[1] * k - A[3];
}
__attribute__((noinline)) double dot(int n) {
  double s0 = 0, s1 = 0;
  for (int i = 0; i + 1 < n; i += 2) {
    s0 += A[i] * B[i];
    s1 += A[i + 1] * B[i + 1];
  }
  return s0 + s1;
}
__attribute__((noinline)) void add4(void) {
  FD[0] = FA[0] + FB[0];
  FD[1] = FA[1] + FB[1];
  FD[2] = FA[2] + FB[2];
  FD[3] = FA[3] + FB[3];
}
__attribute__((noinline)) void scale(float k) {
  FD[0] = FA[7] * k + 1.0f;
  FD[1] = FA[6] * k + 2.0f;
  FD[2] = FA[5] * k + 3.0f;
  FD[3] = FA[4] * k + 4.0f;
}
__attribute__((noinline)) float sumdot(int n) {
  float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
  for (int i = 0; i + 3 < n; i += 4) {
    s0 += FA[i] * FB[i];
    s1 += FA[i + 1] * FB[i + 1];
    s2 += FA[i + 2] * FB[i + 2];
    s3 += FA[i + 3] * FB[i + 3];
  }
  return s0 + s1 + s2 + s3;
}
int main(void) {
  for (int i = 0; i < 16; i++) { A[i] = i * 1.5; B[i] = 16 - i; }
  for (int i = 0; i < 32; i++) { FA[i] = i * 0.25f; FB[i] = 32 - i; }
  add2();
  mix(3.0);
  printf("%g %g %g %g\n", D[0], D[1], D[2], D[3]);
  printf("%g\n", dot(16));
  add4();
  printf("%g %g %g %g\n", FD[0], FD[1], FD[2], FD[3]);
  scale(2.5f);
  printf("%g %g %g %g\n", FD[0], FD[1], FD[2], FD[3]);
  printf("%g\n", sumdot(32));
  return 0;
}
