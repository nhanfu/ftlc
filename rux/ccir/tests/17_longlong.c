long long v;
long long f(void) {
  long long a = 9223372036854775807LL;
  long long b = -9223372036854775807LL - 1;
  v = a;
  v = b;
  return a + b + v;
}
unsigned long long u;
unsigned long long g(void) {
  u = 18446744073709551615ULL;
  return u - 2ULL + 9223372036854775808ULL;
}
int main(void) { return (int)f() + (int)g(); }
