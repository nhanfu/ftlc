int f(int a, int b) {
  int x = a;
  int y = b;
  while (a > 0) { x = x + y; y = y - 1; a = a - 1; }
  return x * y;
}
int main(void) { return f(4, 2) & 255; }
