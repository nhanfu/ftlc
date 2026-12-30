int printf(const char *fmt, ...);
double mix(int a, float b, double c, int d, float e, double f, int g, float h) {
  return (double)a + (double)b + c + (double)d + (double)e + f + (double)g + (double)h;
}
double manyd(double a, double b, double c, double d, double e, double f, double g, double h, double i, double j, double k) {
  return a + b * 2.0 + c * 3.0 + d * 4.0 + e * 5.0 + f * 6.0 + g * 7.0 + h * 8.0 + i * 9.0 + j * 10.0 + k * 11.0;
}
float ff(float x, float y) { return x * y - 0.5f; }
int main(void) {
  double a = mix(1, 1.5f, 2.25, 2, 0.5f, 3.125, 4, 1.25f);
  double b = manyd(1.0, 0.5, 1.5, 2.0, 2.5, 3.0, 1.25, 0.75, 2.25, 1.0, 0.5);
  float c = ff(3.0f, 2.0f);
  printf("%.3f %.3f %.2f\n", a, b, (double)c);
  return ((int)a + (int)b + (int)c) & 127;
}
