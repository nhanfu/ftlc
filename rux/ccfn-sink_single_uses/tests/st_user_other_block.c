int g, h;
int f(int x, int c) {
  int t = x * 7;
  if (c) g = 1;
  h = t;
  return g + h;
}
int main(void) { return f(2, 1); }
