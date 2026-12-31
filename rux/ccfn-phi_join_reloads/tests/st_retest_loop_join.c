int g;
int f(int *p, int n, int c) {
  int i, s = 0;
  for (i = 0; i < n; i++) {
    if (*p == i) s += *p + c;
    if (*p == i) s = s + 1;
  }
  return s;
}
int main(void) { return f(&g, 4, 3); }
