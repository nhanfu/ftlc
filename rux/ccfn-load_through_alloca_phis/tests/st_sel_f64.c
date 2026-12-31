double f(int c) {
  double a = 1.5, b = -2.25;
  double *p = c ? &a : &b;
  return *p;
}
int main(void) { return (int)f(1); }
