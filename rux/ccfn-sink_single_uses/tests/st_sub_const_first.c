int g;
int f(int x) {
  int t = 100 - x;
  int u = t >> 2;
  g = u;
  return g;
}
int main(void) { return f(6); }
