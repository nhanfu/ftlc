int a[64];
int g;
int f(int n) {
  int k = n;
  while (k--) { a[k] = k; g = k; }
  return g + a[2];
}
int main(void) { return f(8); }
