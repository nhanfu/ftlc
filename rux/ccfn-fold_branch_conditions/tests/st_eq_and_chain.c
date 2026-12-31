int f(int a, int b) {
  if (a == 1 && b == 2 && a + b < 10) return 1;
  return 0;
}
int main(void) { return f(1, 2); }
