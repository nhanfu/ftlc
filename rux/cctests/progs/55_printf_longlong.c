#include <stdio.h>
int main(void) {
  long long a = -1234567890123LL;
  unsigned long long b = 18000000000000000000ULL;
  printf("%lld %llu\n", a, b);
  printf("%llx %llo\n", b, b);
  printf("%20lld|\n", a);
  printf("%-20llu|\n", b);
  printf("%ld %lu\n", (long)a, (unsigned long)b);
  return 0;
}
