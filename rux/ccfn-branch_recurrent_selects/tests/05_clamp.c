int f(const int *a, int n, int *clamps) {
  int h = 0, c = 0;
  for (int i = 0; i < n; i++) {
    int v = (h + a[i]) * 3 / 4;
    int big = v > 50;
    h = big ? 50 : v;
    c += big;
  }
  *clamps = c;
  return h;
}
int main(void) { int a[6] = {10, 400, 2, 90, 1, 1}, c; return f(a, 6, &c) + c; }
