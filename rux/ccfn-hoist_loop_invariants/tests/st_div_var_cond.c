int f(int n, int a, int b) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    if (i > 3) t += a / b;
    t += i;
  }
  return t;
}
int main(void) { return f(8, 10, 2); }
