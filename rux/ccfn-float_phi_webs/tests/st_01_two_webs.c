long long f(int n, double x, double y) {
  long long a = __builtin_bit_cast(long long, x);
  long long b = __builtin_bit_cast(long long, y);
  for (int i = 0; i < n; i++) {
    double da = __builtin_bit_cast(double, a);
    double db = __builtin_bit_cast(double, b);
    a = __builtin_bit_cast(long long, da * 1.5 + 2.0);
    b = __builtin_bit_cast(long long, db - 0.25);
  }
  return a ^ b;
}
int main(void) { return (int)f(3, 1.5, 2.5); }
