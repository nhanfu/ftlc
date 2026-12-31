int g;
int f(int n, int a) {
  int t = 0;
  int i = 0;
  while (i < n) {
    i++;
    if (i & 1) { t += a * 4; continue; }
    t += a + g;
  }
  return t;
}
int main(void) { return f(6, 2); }
