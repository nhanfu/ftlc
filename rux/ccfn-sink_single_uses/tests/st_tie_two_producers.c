int g;
int f(int x, int y) {
  int a = x + 1;
  int b = y * 3;
  g = a ^ b;
  return g;
}
int main(void) { return f(2, 5); }
