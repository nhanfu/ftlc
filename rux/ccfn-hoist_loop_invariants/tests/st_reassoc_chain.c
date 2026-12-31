int f(int n, int a, int c) {
  int t = 0;
  for (int i = 0; i < n; i++) t += ((a + i) * 2 + c) * 3 + i;
  return t;
}
int main(void) { return f(5, 1, 2); }
