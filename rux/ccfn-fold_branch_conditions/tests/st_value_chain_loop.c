int f(int n) {
  int r = 0;
  for (int i = 0; i < n; i++) {
    if (i > 2 && i < 6 && i != 4) r += i;
  }
  return r;
}
int main(void) { return f(9); }
