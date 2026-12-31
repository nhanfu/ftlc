double f(int n, double x) {
  long long v = 0x3FF0000000000000LL;
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    v = __builtin_bit_cast(long long, d * x);
  }
  return __builtin_bit_cast(double, v);
}
int main(void) { return (int)f(3, 2.0); }
