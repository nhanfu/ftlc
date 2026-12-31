int f(int n) {
  int a = 1, b = 2, s = 0;
  for (int i = 0; i < n; i++) {
    int *p = (i & 1) ? &a : &b;
    s += *p;
    a += 2;
  }
  return s;
}
int main(void) { return f(5); }
