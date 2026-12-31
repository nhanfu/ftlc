int f(int n) {
  int a = 1, b = 2;
  int s = 0;
  for (int i = 0; i < n; i++) {
    int *p;
    if (i & 1) p = &a; else p = &b;
    s += *p;
    a++;
  }
  return s;
}
int main(void) { return f(5); }
