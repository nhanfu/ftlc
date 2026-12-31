int f(unsigned x, int a) {
  int r = a;
  if ((x - 0) <= 3 || (x - 4) <= 3) r = a + 1;
  return r;
}
int main(void) { return f(2, 5) + f(9, 5); }
