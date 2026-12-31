int sink;
int w(int a) {
  int x = a * 7;
  int y = x - 2;
  sink = a;
  int z = y + 1;
  return a;
}
int main(void) { return w(4); }
