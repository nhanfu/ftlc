int f(int x) {
  int r = 0;
  for (int i = 0; i < 8; i++) {
    int y = i * 3;
    if (y == 0 || y == 3 || y == 6 || y == 9 || y == 12) r += 1;
  }
  return r + x;
}
int main(void) { return f(1); }
