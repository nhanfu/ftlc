int sink;
int f(int n, int *p) {
  int acc = 0;
  for (int i = 0; i < n; ++i) {
    if (i & 1) p[0] = i; else p[0] = acc;
    acc += p[0];
  }
  sink = acc;
  return p[0];
}
int main(void) { int a[2] = {0, 0}; return f(10, a); }
