double g;
double f(int c, double *p) {
  if (c) *p = 1.5; else *p = 2.5;
  return *p + g;
}
int main(void) { double x = 0; return (int)f(1, &x); }
