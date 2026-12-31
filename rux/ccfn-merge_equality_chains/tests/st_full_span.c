volatile int sink;
int f(int x) {
  if (x == 4 || x == 5 || x == 6 || x == 7) sink = 1;
  return x;
}
int main(void) { return f(5); }
