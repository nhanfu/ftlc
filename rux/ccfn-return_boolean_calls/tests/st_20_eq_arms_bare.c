int f(int n) {
  if (n <= 0) return 1;
  if (f(n - 1) == 0) return 0;
  return 1;
}
int main(void) { return f(3) + 2; }
