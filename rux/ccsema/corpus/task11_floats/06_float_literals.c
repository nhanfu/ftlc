double f(double x) {
  double a = 0.1;
  double b = 1e10;
  double c = 1.5e-3;
  double d = 0x1.8p1;
  double e = 1.;
  double g = .5;
  float h = 0.1f;
  float i = 3.0f;
  double j = -2.5;
  float k = -0.25f;
  return a + b + c + d + e + g + x + (double)h + (double)i + j + (double)k;
}

int main(void) {
  return (int)f(2.0);
}
