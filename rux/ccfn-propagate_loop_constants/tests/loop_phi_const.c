int f(int n) {
  int x = 0;
  while (n > 0) {
    int y = 5;
    x += y;
    n--;
  }
  return x;
}
int g(int n, int k) {
  int s = 1;
  for (int i = 0; i < n; i++) {
    s = s + 3;
    k = 3;
    s += k;
  }
  return s;
}
int main(void) { return f(4) + g(3, 1); }
