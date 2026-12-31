double g(double x);
double f(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    v = __builtin_bit_cast(long long, d * 1.5 + x);
  }
  double r = __builtin_bit_cast(double, v);
  return r * r - x;
}
int main(void) { return (int)f(3, 2.0); }
