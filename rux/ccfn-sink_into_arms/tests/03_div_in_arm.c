int f(int a, int b, int c) {
  int x = a / (b | 1);
  if (c) { int y = x + 2; return y * y; }
  return -1;
}
int main(void) { return f(100, 3, 1); }
