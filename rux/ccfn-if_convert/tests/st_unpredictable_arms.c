int f(int c, int a, int b) {
  int r;
  if (__builtin_unpredictable(c > a)) r = a * 3 + b; else r = b - 7;
  return r;
}
int main(void) { return f(2, 1, 4); }
