int f(int n, int *p, int c) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    if (c && i > 1) t += *p;
    t += i;
  }
  return t;
}
int main(void) { int a = 5; return f(5, &a, 1); }
