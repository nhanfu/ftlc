int f(int a, int k) {
  int x;
  int r = 0;
  if (k) r = a; else r = 2;
  x = a * 2;
  return r + x;
}
int main(void) { return f(4, 1); }
