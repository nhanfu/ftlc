unsigned long m, n;
int f(unsigned long x, unsigned long y) {
  unsigned long p = x + 5;
  unsigned long q = y / 10;
  unsigned long r = x / 7;
  m = q + r;
  n = p << 1;
  return (int)(m + n);
}
int main(void) { return f(3, 9); }
