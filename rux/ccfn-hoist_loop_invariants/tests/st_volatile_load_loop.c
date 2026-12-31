volatile int v = 2;
int f(int n) {
  int t = 0;
  for (int i = 0; i < n; i++) t += v;
  return t;
}
int main(void) { return f(5); }
