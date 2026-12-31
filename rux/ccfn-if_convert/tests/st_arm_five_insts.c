int f(int c, int a) {
  int r;
  if (c) r = a + 1 + (a * 2) + (a ^ 3);
  else r = a - 1;
  return r;
}
int main(void) { return f(1, 2); }
