int f(int x, int n, int m) {
  int r = 0;
  for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
      if (x < n && x < 10 && i < 5) r += j;
  return r;
}
int main(void) { return f(3, 4, 5); }
