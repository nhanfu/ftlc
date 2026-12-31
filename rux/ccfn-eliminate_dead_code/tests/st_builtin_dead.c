double bd(double a, int n) {
  double s = __builtin_sqrt(a);
  int p = __builtin_popcount(n);
  int c = __builtin_ctz(n | 8);
  return a + 1.0;
}
int main(void) { return (int)bd(9.0, 6); }
