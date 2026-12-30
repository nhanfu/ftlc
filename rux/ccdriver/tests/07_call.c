int fib(int n) {
  if (n < 2) return n;
  return fib(n - 1) + fib(n - 2);
}
int add3(int a, int b, int c) {
  return a + b * 2 + c * 3;
}
int main(void) {
  return (fib(10) + add3(1, 2, 3)) & 255;
}
