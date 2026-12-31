int f(int x, int y) {
  int r = 0;
  if (x == 2) {
    if (y) r = 1;
    if (x == 1) r = 2;
  }
  return r;
}
int main(void) { return f(2, 1) + f(3, 0); }
