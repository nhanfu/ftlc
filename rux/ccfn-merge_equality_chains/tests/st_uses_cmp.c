volatile int sink;
int f(int x, int y) {
  int a = (x == 1);
  if (x == 1 || x == 2 || x == 3) sink = a + y;
  return a;
}
int main(void) { return f(1, 2); }
