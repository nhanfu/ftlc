int f(int c, int a, int b) {
  int x = a, y = b;
  if (c > 1) { x = b; y = a; }
  return x * 10 + y;
}
int main(void) { return f(2, 1, 2); }
