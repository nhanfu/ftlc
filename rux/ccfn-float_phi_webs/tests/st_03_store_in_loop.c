long long buf[4];
long long f(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    v = __builtin_bit_cast(long long, d * 0.5 + 1.0);
    buf[i & 3] = v;
  }
  return v;
}
int main(void) { return (int)f(3, 2.0) + (int)buf[0]; }
