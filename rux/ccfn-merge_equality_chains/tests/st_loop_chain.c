int f(int x) {
  while (x < 100) {
    if (x == 1 || x == 2 || x == 3) return 7;
    x++;
  }
  return x;
}
int main(void) { return f(0); }
