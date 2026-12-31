double f(int n) {
  long long v = 0;
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    v = __builtin_bit_cast(long long, d + 1.0);
  }
  return __builtin_bit_cast(double, v);
}
int main(void) { return (int)f(5); }
