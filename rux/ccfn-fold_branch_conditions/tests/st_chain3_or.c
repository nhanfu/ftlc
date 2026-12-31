int f(int a, int b, int c) {
  if (a < 0 || b < 0 || c < 0) return 1;
  return 0;
}
int main(void) { return f(1, -2, 3); }
