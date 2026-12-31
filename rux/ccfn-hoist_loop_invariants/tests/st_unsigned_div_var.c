unsigned f(unsigned n, unsigned a, unsigned b) {
  unsigned t = 0;
  for (unsigned i = 0; i < n; i++) {
    if (b != 0) t += a / b;
    t += i % 3;
  }
  return t;
}
int main(void) { return (int)f(5, 100, 7); }
