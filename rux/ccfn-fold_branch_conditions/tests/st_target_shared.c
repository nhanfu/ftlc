int f(int a, int b) {
  if (a < 0) return 1;
  if (b < 0 && a < 9) return 1;
  return 0;
}
int main(void) { return f(-1, 2) + f(3, -4); }
