double f(int n) {
  long long v = __builtin_bit_cast(long long, 1.0);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    v = __builtin_bit_cast(long long, d * 2.0);
  }
  return __builtin_bit_cast(double, v);
}
int main(void) { return (int)f(4); }
