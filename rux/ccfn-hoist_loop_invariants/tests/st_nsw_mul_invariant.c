int f(int n, int a, int b) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    int m = a * b;
    t += m + i;
  }
  return t;
}
int main(void) { return f(4, 3, 5); }
