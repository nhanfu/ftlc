int g[4];
int f(int i) {
  int a = g[i & 3];
  int x = -i;
  int y = a + x;
  return y * a;
}
int main(void) { g[0] = 4; return f(2); }
