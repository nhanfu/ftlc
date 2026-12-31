int f(unsigned x, int a, int b) {
  int r = (x - 0) <= 3 || (x - 4) <= 3 ? a : b;
  return r + 1;
}
int main(void) { return f(2, 5, 7) + f(9, 5, 7); }
