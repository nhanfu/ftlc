int g, h, k, l;
int f(int x) {
  int t = x * 11;
  g = x + 1;
  h = x + 2;
  k = x + 3;
  l = x + 4;
  return g + h + k + l + t;
}
int main(void) { return f(2); }
