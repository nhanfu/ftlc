static int bonus[4] = {100, 200, 300, 400};
int f(const int *a, int n, int k) {
  int s = 0, i = 0;
  while (i < n) {
    int t = bonus[k & 3];
    int v = a[i++];
    if (v > 10) {
      s += t * v;
      continue;
    }
  }
  return s;
}
int main(void) { int a[5] = {1, 20, 3, 40, 5}; return f(a, 5, 2) % 251; }
