volatile int sink;
int f(int x) {
  if (x == 2 || x == 3 || x == 2 || x == 4) sink = 1;
  return x;
}
int main(void) { return f(2); }
