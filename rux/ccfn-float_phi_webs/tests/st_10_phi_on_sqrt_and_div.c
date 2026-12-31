double f(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    if (d > 1.0) {
      v = __builtin_bit_cast(long long, d / 2.0);
    } else {
      v = __builtin_bit_cast(long long, d * d + 1.0);
    }
  }
  return __builtin_bit_cast(double, v);
}
int main(void) { return (int)f(4, 3.0); }
