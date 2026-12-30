int m(int a, int b) {
  int q = a / (b | 1);
  if (a > b) return a - b;
  int r = q + 2;
  return b;
}
int main(void) { return m(9, 4); }
