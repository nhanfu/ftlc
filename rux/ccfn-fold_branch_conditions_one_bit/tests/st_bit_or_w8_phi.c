int f(unsigned x) {
  int r;
  if ((x - 0) <= 3 || (x - 4) <= 3) r = 5;
  else r = 6;
  return r;
}
int g(unsigned x, int a) {
  int r = a;
  if ((x - 16) <= 15 || (x - 32) <= 15) r = a + 1;
  return r;
}
int main(void) { return f(1) + g(40, 3); }
