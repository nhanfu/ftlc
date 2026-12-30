int printf(const char *fmt, ...);
double weights[5] = { 1.5, 2.25, -0.5, 4.0, 0.75 };
float fweights[3] = { 0.5f, 1.25f, 3.5f };
int main(void) {
  double sum = 0.0;
  float fsum = 0.0f;
  double *p = weights;
  for (int i = 0; i < 5; i++) sum += p[i] * (i + 1);
  for (int i = 0; i < 3; i++) fsum += fweights[i] * (float)(i + 2);
  printf("%.3f %.3f %.2f %.2f\n", sum, (double)fsum, p[2], (double)fweights[1]);
  return ((int)(sum * 2.0) + (int)(fsum * 2.0)) & 127;
}
