int f(int a, int b, int c) {
  int r;
  if (a < 0 && b < 0) r = 1;
  else if (c < 0 && a < 5) r = 2;
  else r = 3;
  return r + a + b;
}
int main(void) { return f(-1, -2, 3); }
