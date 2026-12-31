int g;
int rd(void) __attribute__((pure));
int rd(void) { return g * 2; }
int f(int n) {
  int t = 0;
  for (int i = 0; i < n; i++) t += rd() + i;
  return t;
}
int main(void) { g = 4; return f(5); }
