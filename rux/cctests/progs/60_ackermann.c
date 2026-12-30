#include <stdio.h>
static long ack(long m, long n) {
  if (m == 0) return n + 1;
  if (n == 0) return ack(m - 1, 1);
  return ack(m - 1, ack(m, n - 1));
}
static unsigned long fib(unsigned n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
int main(void) {
  printf("%ld %ld %ld\n", ack(2, 3), ack(3, 3), ack(1, 10));
  printf("%lu\n", fib(20));
  return 0;
}
