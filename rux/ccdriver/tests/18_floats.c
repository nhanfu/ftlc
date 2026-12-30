double dadd(double a, double b) { return a + b; }
float fadd(float a, float b) { return a + b; }
int cmp(double a, double b) {
  int r = 0;
  if (a < b) r = r | 1;
  if (a == b) r = r | 2;
  if (a > b) r = r | 4;
  return r;
}
int main(void) {
  double x = 2.5;
  double y = 3.5;
  float f = 1.25f;
  double z = dadd(x, y) + fadd(f, 1.5f) + (double)cmp(x, y);
  return (int)(z * 2.0);
}
