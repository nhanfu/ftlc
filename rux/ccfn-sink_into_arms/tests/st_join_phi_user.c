int g, h;
int f(int c, int d) {
  int t = g * 4;
  int r;
  if (c) r = t;
  else r = d;
  h = r;
  return h;
}
int main(void) { return f(1, 2); }
