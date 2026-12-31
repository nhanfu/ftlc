volatile int sink;
int f(int x) {
  if (x == -3 || x == -1 || x == 2) sink = 1;
  return x;
}
int main(void) { return f(-1); }
