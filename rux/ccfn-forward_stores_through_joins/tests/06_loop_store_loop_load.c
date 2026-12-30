int h;
int f(int n, int *p, int *q) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    if (i % 3 == 0) { p[0] = i; } else { q[0] = i; }
    t += p[0] + q[0] + h;
  }
  return t;
}
int main(void) { int a[2] = {0,0}; return f(7, a, a + 1); }
