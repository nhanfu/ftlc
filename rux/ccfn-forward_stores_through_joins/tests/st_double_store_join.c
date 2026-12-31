double g;
double f(int c, double *dp) {
  if (c) *dp = 0.5; else *dp = g;
  return *dp + 1.0;
}
int main(void) { double x = 0.0; return (int)f(1, &x); }
