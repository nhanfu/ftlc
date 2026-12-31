static int sq(int x) __attribute__((const));
static int sq(int x) { return x * x; }
int f(int n, int a) {
  int t = 0;
  for (int i = 0; i < n; i++) t += sq(a) + i;
  return t;
}
int main(void) { return f(5, 3); }
