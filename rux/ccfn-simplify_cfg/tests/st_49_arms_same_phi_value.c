int f(int c, int x) {
  int r;
  if (c) r = x;
  else r = x;
  return r + 2;
}
int main(void) { return f(1, 5) + f(0, 2); }
