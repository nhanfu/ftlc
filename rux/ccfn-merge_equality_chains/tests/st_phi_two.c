volatile int sink;
int f(int x, int y, int z) {
  int r = y, s = y;
  if (x == 1 || x == 2 || x == 3) { r = 9; s = z; }
  else { r = 9; s = y; }
  return r + s;
}
int main(void) { return f(2, 3, 4); }
