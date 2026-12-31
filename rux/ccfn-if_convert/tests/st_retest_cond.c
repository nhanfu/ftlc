int f(int c, int a) {
  int r = a;
  if (c > 0) { if (c > 0) r = a + 2; else r = 5; }
  else r = a - 2;
  return r;
}
int main(void) { return f(1, 3); }
