double f(int c) {
  double a = 1.5, b = -2.25;
  double *p = c ? &a : &b;
  double v = *p;
  return v < 0.0 ? -v : v;
}
int main(void) { return (int)f(0); }
