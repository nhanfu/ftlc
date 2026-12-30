int f(int a, int b, int c) {
  int x = a * b;
  if (c) { int z = x + 1; return z; }
  int w = a + b;
  return w;
}
int main(void) { return f(5, 6, 0); }
