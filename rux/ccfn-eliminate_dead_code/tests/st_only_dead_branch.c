int ob(int a, int b) {
  int x = a * 3;
  int y = b * 5;
  if (a > b) return x;
  return b;
}
int main(void) { return ob(2, 7); }
