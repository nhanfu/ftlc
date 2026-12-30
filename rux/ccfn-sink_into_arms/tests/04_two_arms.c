int f(int *p, int c, int d) {
  int x = *p;
  int y = x * 3;
  if (c) {
    if (d) return y;
    return x + 7;
  }
  return 1;
}
int main(void) { int v = 4; return f(&v, 1, 1); }
