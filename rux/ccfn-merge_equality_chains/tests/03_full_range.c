volatile int sink;
int f(int x) {
  if (x == 10 || x == 11 || x == 12 || x == 13) sink = x;
  return x + 1;
}
int g(int x) {
  int r = 0;
  if (x == 0 || x == 1 || x == 2) r = 4;
  if (x == 20 || x == 21 || x == 22 || x == 23 || x == 24 || x == 25) r += 9;
  return r;
}
int main(void) { return f(11) + g(21); }
