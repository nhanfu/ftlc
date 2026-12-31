int f(int a, int b) {
  int r;
  if (a < 0 || b < 0) r = 1; else r = 2;
  return r + a;
}
int main(void) { return f(-1, 2) + f(3, 4); }
