int a[64];
int f(int n) {
  int k = n;
  while (k--) a[k] = k * 3;
  return a[0];
}
int main(void) { return f(10); }
