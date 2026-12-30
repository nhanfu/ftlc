int printf(const char *fmt, ...);
int fib(int n) {
  if (n < 2) return n;
  return fib(n - 1) + fib(n - 2);
}
int main(void) {
  int s = 0;
  for (int i = 0; i < 4; i++) s += fib(33);
  printf("%d\n", s);
  return 0;
}
