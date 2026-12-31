int f(int n) {
  int b;
  if (n <= 0) return 1;
  if (f(n - 1)) b = 1;
  else b = 0;
  return b;
}
int main(void) { return f(3); }
