int f(int n, int a) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    int v;
    if (i & 1) v = a * 3; else v = i + a;
    t += v;
  }
  return t;
}
int main(void) { return f(6, 2); }
