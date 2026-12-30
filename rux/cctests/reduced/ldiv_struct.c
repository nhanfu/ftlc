#include <stdio.h>
#include <stdlib.h>
int main(void) {
  ldiv_t r = ldiv(-100000000001L, 7L);
  printf("%ld %ld\n", r.quot, r.rem);
  return 0;
}
