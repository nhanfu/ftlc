int f(int c, int a, int b) {
  int r;
  if (__builtin_expect(c, 0)) r = a + b * 3; else r = a - b;
  return r;
}
int main(void) { return f(0, 2, 3); }
