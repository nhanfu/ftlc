volatile int sink;
int f(int x, int y) {
  int r = y;
  if (x == 4 || x == 5 || x == 7) r = y + 1;
  return r;
}
int main(void) { return f(5, 2); }
