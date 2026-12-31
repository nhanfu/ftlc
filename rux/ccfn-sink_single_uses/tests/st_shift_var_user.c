int g;
int f(int x, int s) {
  int t = x + 1;
  int u = t << s;
  g = u;
  return g;
}
int main(void) { return f(2, 3); }
