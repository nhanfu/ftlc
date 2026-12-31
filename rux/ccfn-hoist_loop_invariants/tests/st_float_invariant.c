double f(int n, double a, double b) {
  double t = 0.0;
  for (int i = 0; i < n; i++) t += a * b + (double)i;
  return t;
}
int main(void) { return (int)f(4, 1.5, 2.0); }
