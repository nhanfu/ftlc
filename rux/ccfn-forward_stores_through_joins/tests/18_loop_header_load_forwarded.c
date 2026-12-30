int f(int n, int *p, int *q) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    if (i & 1) q[0] = i; else p[0] = i;
    s += p[0] + q[0];
  }
  return s;
}
int main(void) { int a[2] = {0, 0}; return f(5, a, a + 1); }
