int g;
int f(int n, int m, int *p) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) t += *p * 3 + j;
    *p = i;
  }
  return t;
}
int main(void) { int a = 1; return f(3, 3, &a); }
