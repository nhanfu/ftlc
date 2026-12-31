int f(int n) {
  if (n <= 0) return 1;
  if (f(n - 1)) return 1;
  return 0;
  return 7;
}
int main(void) { return f(3); }
