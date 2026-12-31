long long f(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    v = __builtin_bit_cast(long long, d * 1.5 + 2.0);
  }
  return v;
}
double g(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    double t = d / 2.0 - 1.0;
    v = __builtin_bit_cast(long long, t);
  }
  return __builtin_bit_cast(double, v);
}
int main(void) { return (int)f(3, 1.5) + (int)g(2, 4.0); }
