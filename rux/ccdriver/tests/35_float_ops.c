int printf(const char *fmt, ...);
double gbase = 1.5;
double combine(double a, float b, int c) { return a * b + (double)c; }
int main(void) {
  double x = 7.5;
  double y = -2.25;
  float f = 1.5f;
  double q = x / y;
  int i = (int)(x / y);
  unsigned u = (unsigned)(x + 20.0);
  double z = combine(q, f, i);
  double neg = -z;
  int flags = (x > 0.0) + (y < 0.0) * 2 + (x == 7.5) * 4 + (f == 1.5f) * 8 + (x != y) * 16;
  printf("%.4f %.4f %.4f %d %u %.3f %d\n", q, z, neg, i, u, gbase, flags);
  return ((int)(q + z + gbase) + flags) & 127;
}
