volatile int sink;
int f(int x, int y) {
  if (x == 1 || x == 2 || x == 5) sink = 1;
  return y + x;
}
int g(int x) {
  int r = 0;
  if (x == 3 || x == 4 || x == 6 || x == 7) r = 7;
  return r;
}
int main(void) { f(1, 2); return g(4); }
