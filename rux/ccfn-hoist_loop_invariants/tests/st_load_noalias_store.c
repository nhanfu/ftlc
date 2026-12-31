int g1, g2;
int f(int n) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    t += g1;
    g2 = i;
  }
  return t;
}
int main(void) { g1 = 3; return f(4); }
