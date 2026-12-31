int f(int c, int a, int b) {
  int r;
  if (c) r = a * b + a; else r = b;
  return r;
}
int main(void) { return f(1, 6, 7); }
