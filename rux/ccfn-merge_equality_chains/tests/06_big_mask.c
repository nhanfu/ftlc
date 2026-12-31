volatile int sink;
int f(int x) {
  if (x == 0 || x == 2 || x == 63 || x == 40 || x == 1) sink = x;
  return x;
}
int g(int x) {
  if (x == 5 || x == 7 || x == 9) sink = x;
  return x;
}
int main(void) { return f(63) + g(9); }
