long f(long n, long a, long b, long c) {
  long s = 0;
  for (long i = 0; i < n; i++) { s = s + a; s = s + b; s = s + c; }
  return s;
}
int main(void) { return (int)f(10, 3, 4, 5); }
