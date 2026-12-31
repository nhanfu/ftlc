int g;
int f(int x, int y) {
  int p = x + 1;
  int q = y + 2;
  int t = p * q;
  g = t;
  return g;
}
int main(void) { return f(2, 5); }
