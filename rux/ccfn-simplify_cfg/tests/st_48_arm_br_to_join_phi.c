int g;
int f(int c, int x) {
  int r = x;
  if (c) { r = x + 1; }
  g = r;
  return r;
}
int main(void) { return f(1, 5) + g; }
