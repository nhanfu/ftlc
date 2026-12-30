double dadd(double a, double b) { return a + b; }
float fadd(float a, float b) { return a + b; }
int cmps(double a, double b) {
  int r = 0;
  if (a == b) r = r | 1;
  if (a != b) r = r | 2;
  if (a < b) r = r | 4;
  if (a <= b) r = r | 8;
  if (a > b) r = r | 16;
  if (a >= b) r = r | 32;
  return r;
}
int main(void) {
  double nan = 0.0 / 0.0;
  double x = 2.5;
  double y = 3.5;
  int r = cmps(x, y) + cmps(y, x) * 3 + cmps(x, x) * 5 + cmps(nan, x) * 7;
  float f1 = 1.25f;
  float f2 = 2.5f;
  double z = dadd(fadd(f1, f2), 1.5);
  unsigned u = 3000000000u;
  double du = (double)u;
  unsigned long ul = 10000000000000000000ul;
  double dul = (double)ul;
  int i = (int)(z + (du - 3000000000.0) + (dul - 10000000000000000000.0));
  int neg = (int)(-3.7);
  return (r + i + neg + 1000) % 200;
}
