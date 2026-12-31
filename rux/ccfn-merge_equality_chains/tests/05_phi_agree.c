int f(int x, int y) {
  int r = y;
  if (x == 1 || x == 2 || x == 5) r = 9;
  else r = y + 1;
  return r;
}
int g(int x, int y) {
  int r;
  if (x == 1) r = 3;
  else if (x == 2) r = 4;
  else if (x == 5) r = 5;
  else r = y;
  return r + y;
}
int main(void) { return f(2, 3) + g(5, 1); }
