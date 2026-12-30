int printf(const char *fmt, ...);
double clampd(double x, double lo, double hi) {
  if (x < lo) return lo;
  if (x > hi) return hi;
  return x;
}
int main(void) {
  double vals[6] = { -3.5, 0.0, 1.25, 5.5, 2.0, -0.5 };
  double sum = 0.0;
  int flags = 0;
  for (int i = 0; i < 6; i++) {
    double v = clampd(vals[i], 0.0, 4.0);
    sum += v;
    double t = vals[i] > 1.0 ? vals[i] * 2.0 : vals[i] - 1.0;
    sum += t;
    if (vals[i] >= 1.0) flags += 1;
    if (vals[i] == 2.0) flags += 2;
    if (vals[i] <= 0.0) flags += 4;
  }
  long big = 5000000000L;
  double db = (double)big;
  long back = (long)db;
  float ff = (float)-2.75;
  int fi = (int)ff;
  printf("%.3f %d %.1f %ld %d\n", sum, flags, db, back, fi);
  return ((int)(sum * 2.0) + flags + fi) & 127;
}
