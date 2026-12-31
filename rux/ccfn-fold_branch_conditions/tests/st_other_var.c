int f(int a, int b, int c) {
  if (a < 10 && b > 20) return c;
  if (b == 4 || c > 7) return 2;
  return 0;
}
int main(void) { return f(1, 21, 3) + f(0, 4, 0); }
