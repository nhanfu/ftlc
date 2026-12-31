int f(int n) {
  int x = 1, y = 2;
  for (int i = 0; i < n; i++) {
    int t;
    if (i & 1) t = x; else t = y;
    x = y; y = t + i;
  }
  return x * 31 + y;
}
int main(void) { return f(7); }
