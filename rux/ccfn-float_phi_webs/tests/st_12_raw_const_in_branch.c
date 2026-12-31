double f(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    if (d > x) v = 0x4000000000000000LL;
    else v = __builtin_bit_cast(long long, d + x);
  }
  return __builtin_bit_cast(double, v);
}
int main(void) { return (int)f(3, 2.0); }
