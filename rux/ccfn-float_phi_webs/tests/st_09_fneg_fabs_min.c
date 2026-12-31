double f(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    double t = -d;
    double u = t < 0.0 ? t : d;
    v = __builtin_bit_cast(long long, u * 0.75);
  }
  return __builtin_bit_cast(double, v);
}
int main(void) { return (int)f(3, 2.0); }
