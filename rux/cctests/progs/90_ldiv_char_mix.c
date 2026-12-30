#include <stdio.h>
#include <stdlib.h>
int main(void) {
  ldiv_t r = ldiv(-100000000001L, 7L);
  lldiv_t q = lldiv(9000000000000000007LL, -1000LL);
  printf("%ld %ld\n", r.quot, r.rem);
  printf("%lld %lld\n", q.quot, q.rem);
  signed char sc = -128;
  printf("%d %d\n", sc / -1, sc % 7);
  return 0;
}
