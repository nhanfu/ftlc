int f(int a, int b, int c) {
  int x = a * b;
  if (c) return x + 1;
  return 0;
}
int main(void) { return f(3, 4, 1); }
