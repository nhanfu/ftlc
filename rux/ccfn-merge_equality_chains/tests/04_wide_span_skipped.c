volatile int sink;
int f(int x) {
  if (x == 1 || x == 70 || x == 3) sink = x;
  return x;
}
int g(int x) {
  if (x == -40 || x == 0 || x == 30 || x == 50) sink = 2;
  return x;
}
int main(void) { return f(3) + g(0); }
