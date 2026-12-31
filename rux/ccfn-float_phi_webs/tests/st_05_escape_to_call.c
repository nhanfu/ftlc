extern void sink(long long);
void f(int n, double x) {
  long long v = __builtin_bit_cast(long long, x);
  for (int i = 0; i < n; i++) {
    double d = __builtin_bit_cast(double, v);
    v = __builtin_bit_cast(long long, d * 3.0);
    sink(v);
  }
}
int main(void) { f(3, 1.0); return 0; }
