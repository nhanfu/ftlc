int g;
int f(int x, int y) {
  int t = x * 3;
  int s = __builtin_add_overflow(x, y, &g);
  return t + s + g;
}
int main(void) { return f(2, 5); }
