int printf(const char *fmt, ...);
float af(float x, float y) { return x * y + x / y; }
double ad(double x, double y) { return x * y + x / y; }
int main(void) {
  float f1 = 0.1f, f2 = 3.14159265f, f3 = 1.0f / 3.0f;
  double d1 = 0.1, d2 = 3.141592653589793, d3 = 1.0 / 3.0;
  float f4 = af(f1, f2);
  double d4 = ad(d1, d2);
  float f5 = 1e-20f;
  double d5 = 1e-200;
  float f6 = 1e20f;
  double d6 = 1e200;
  float f7 = -0.0f;
  double d7 = -0.0;
  double inf = 1.0 / 0.0;
  double ninf = -1.0 / 0.0;
  double nan = 0.0 / 0.0;
  printf("%.9g %.9g %.9g %.9g\n", (double)f1, (double)f2, (double)f3, (double)f4);
  printf("%.17g %.17g %.17g %.17g\n", d1, d2, d3, d4);
  printf("%.9g %.17g %.9g %.17g\n", (double)f5, d5, (double)f6, d6);
  printf("%.1f %.1f %.1f %.1f\n", (double)f7, d7, inf, ninf);
  printf("%f %d %d\n", nan, nan == nan, nan != nan);
  return 0;
}
