int f(int n) {
  if (n <= 0) return 1;
  return f(n - 1) != 0;
}
int main(void) { return f(3); }
