double f(int n, int m, double x) {
  long long v = __builtin_bit_cast(long long, x);
  long long w = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      double d = __builtin_bit_cast(double, v);
      v = __builtin_bit_cast(long long, d * 1.001 + 0.5);
      w = __builtin_bit_cast(long long, __builtin_bit_cast(double, w) + d);
    }
  }
  return __builtin_bit_cast(double, v) + __builtin_bit_cast(double, w);
}
int main(void) { return (int)f(2, 3, 1.0); }
