int f(const int *a, int n) {
  int h = 100, hits = 0;
  for (int i = 0; i < n; i++) {
    int v = h - a[i] * 2 - 3;
    if (v < 0) { v = 0; hits += 1; }
    h = v;
  }
  return h + hits * 1000;
}
int main(void) { int a[6] = {10, 40, 2, 90, 1, 1}; return f(a, 6) & 255; }
