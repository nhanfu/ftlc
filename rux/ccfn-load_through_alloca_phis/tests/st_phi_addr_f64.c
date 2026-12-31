double f(int c) {
  double a = 0.5, b = 2.0;
  double *p;
  if (c) p = &a; else p = &b;
  return *p * 2.0;
}
int main(void) { return (int)f(1); }
