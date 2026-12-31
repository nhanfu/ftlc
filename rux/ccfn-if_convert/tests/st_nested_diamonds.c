int f(int a, int b, int c) {
  int r;
  if (a) { if (b) r = c + 1; else r = c - 1; }
  else r = c * 2;
  return r;
}
int main(void) { return f(1, 0, 4); }
