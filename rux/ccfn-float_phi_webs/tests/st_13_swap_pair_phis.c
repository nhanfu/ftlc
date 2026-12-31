double f(int n, double x) {
  long long a = __builtin_bit_cast(long long, x);
  long long b = __builtin_bit_cast(long long, 3.0);
  for (int i = 0; i < n; i++) {
    long long t = a;
    a = b;
    b = __builtin_bit_cast(long long, __builtin_bit_cast(double, t) * 1.25);
  }
  return __builtin_bit_cast(double, a) + __builtin_bit_cast(double, b);
}
int main(void) { return (int)f(3, 2.0); }
