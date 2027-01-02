int f(const int *a, int n, int *count) {
  int m = 0, cnt = 0;
  for (int i = 0; i < n; i++) {
    int x = a[i];
    if (x > m) { m = x; cnt++; }
  }
  *count = cnt;
  return m;
}
int main(void) { int a[6] = {3, 9, 2, 11, 4, 20}, c; return f(a, 6, &c) * 10 + c; }
