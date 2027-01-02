int f(const int *a, int n, int lim, int *last) {
  int acc = 1, seen = 0, idx = -1;
  for (int i = 0; i < n; i++) {
    int x = acc * 5 + a[i];
    acc = x > lim ? x - lim : x;
    idx = x > lim ? i : idx;
  }
  *last = idx;
  return acc + seen;
}
int main(void) { int a[5] = {1, 2, 3, 4, 5}, l; return (f(a, 5, 17, &l) + l) & 255; }
