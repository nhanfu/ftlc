int f(int n) {
  if (n <= 0) return 1;
  if (f(n - 1) == 0) return 0;
  if (f(n - 2)) return 1;
  return f(n - 3) != 0;
}
int main(void) { return f(6); }
