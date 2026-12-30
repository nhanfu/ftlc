int fib(int n) {
  if (n < 2) return n;
  return fib(n - 1) + fib(n - 2);
}
long fact(int n) {
  if (n <= 1) return 1;
  return (long)n * fact(n - 1);
}
int main(void) {
  return (int)((fib(10) + (int)(fact(6) & 255)) & 255);
}
