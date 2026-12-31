int f(int a, int b, int c) {
  if (a < 10 && b > 20 && c == 3) return 1;
  return 0;
}
int main(void) { return f(1, 21, 3); }
