double f(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  long long cnt = 0;
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    v = __builtin_bit_cast(long long, d * 1.5);
    cnt = cnt + 1;
  }
  return __builtin_bit_cast(double, v) + (double)cnt;
}
int main(void) { return (int)f(3, 2.0); }
