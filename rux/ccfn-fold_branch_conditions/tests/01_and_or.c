int both(int a, int b) {
  if (a < 10 && b > 20) return 1;
  return 0;
}
int either(int a, int b) {
  int r = 0;
  if (a < 0 || b < 0) r = 1;
  return r;
}
int chain(int a, int b, int c) {
  if ((a > 0 && b > 0) || c != 0) return a + b;
  return c;
}
int main(void) { return both(1, 2) + either(3, 4) + chain(5, 6, 7); }
