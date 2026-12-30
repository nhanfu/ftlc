int g;
int f(int a, int b) {
  int x = a - 3;
  int y = a + b;
  g = x;
  return y * b;
}
int main(void) { return f(9, 2); }
