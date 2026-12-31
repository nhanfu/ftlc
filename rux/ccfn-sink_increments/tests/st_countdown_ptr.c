int a[64];
int f(int *p, int n) {
  int k = n;
  while (k--) p[k] = k + p[k + 1];
  return p[0];
}
int main(void) { return f(a, 9); }
