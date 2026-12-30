#include <stdio.h>
int main(void) {
  long long a = 0x7fffffffffffffffLL;
  long long b = -9000000000000000000LL;
  unsigned long long c = 18446744073709551615ULL;
  printf("%lld\n", a + 1);
  printf("%lld\n", b * 2);
  printf("%llu\n", c + 2);
  printf("%lld %lld\n", b / 7, b % 7);
  printf("%llu\n", (unsigned long long)b);
  printf("%lld\n", (long long)c);
  printf("%d\n", a > b);
  return 0;
}
