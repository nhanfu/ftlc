volatile int sink;
int f(int x, int y) {
  int r;
  if (x == 1 || x == 2 || x == 3) r = 5;
  else r = 5;
  sink = r;
  return r + y;
}
int main(void) { return f(2, 1); }
