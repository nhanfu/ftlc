void vadd(float *a, const float *b, const float *c, int n) {
  for (int i = 0; i < n; i++) a[i] = b[i] * c[i] + 1.0f;
}
void vaddd(double *a, const double *b, const double *c, int n) {
  for (int i = 0; i < n; i++) a[i] = b[i] + c[i] * 2.0;
}
int main(void) {
  float a[16], b[16], c[16];
  double x[8], y[8], z[8];
  for (int i = 0; i < 16; i++) { b[i] = (float)i; c[i] = (float)(i + 1); a[i] = 0; }
  for (int i = 0; i < 8; i++) { y[i] = i; z[i] = i * 0.5; x[i] = 0; }
  vadd(a, b, c, 16);
  vaddd(x, y, z, 8);
  return (int)a[3] + (int)x[2];
}
