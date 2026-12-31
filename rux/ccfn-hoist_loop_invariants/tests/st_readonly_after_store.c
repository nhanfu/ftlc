int g;
int rd(int *p) __attribute__((pure));
int rd(int *p) { return *p + 1; }
int f(int n, int *p) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    *p = i;
    t += rd(p);
  }
  return t + g;
}
int main(void) { int a = 0; return f(4, &a); }
