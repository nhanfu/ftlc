int printf(const char *fmt, ...);
int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }
int sub(int a, int b) { return a - b; }
int neg(int a, int b) { return b - a; }
int (*ops[3])(int, int) = { add, mul, sub };
int apply(int (*f)(int, int), int a, int b) { return f(a, b); }
int main(void) {
  int r = 0;
  for (int i = 0; i < 3; i++) {
    int v = ops[i](7, 3);
    r += v;
    printf("%d ", v);
  }
  int u = apply(neg, 20, 5);
  printf("%d %d\n", u, r);
  return (u + r) & 127;
}
