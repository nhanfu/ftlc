int a[64];
int f(int n) {
  int k = n;
  int s = 0;
  while (k-- != 0) { a[k] = k; s += k; }
  return s;
}
int main(void) { return f(8); }
