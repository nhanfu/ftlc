int f(int n, int *p, int *q) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    t += *p;
    *q = t;
  }
  return t;
}
int main(void) { int a = 1, b = 0; return f(5, &a, &b); }
