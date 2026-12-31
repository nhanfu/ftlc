int g;
int f(int x) {
  int a = x + 1;
  int b = a << 2;
  int c = b - 3;
  int d = c ^ 9;
  g = d;
  return g;
}
int main(void) { return f(2); }
