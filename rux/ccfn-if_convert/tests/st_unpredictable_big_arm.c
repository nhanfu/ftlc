int f(int c, int a) {
  int r;
  if (__builtin_unpredictable(c)) r = a + 1 + (a * 2) + (a ^ 3) + (a << 1) + (a & 7) + (a | 9) + (a - 4);
  else r = a - 1;
  return r;
}
int main(void) { return f(1, 2); }
