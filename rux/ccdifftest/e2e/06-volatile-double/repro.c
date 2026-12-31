#include <stdio.h>
int main(void) {
  volatile double d = 1;
  d += 0.5;
  printf("%d %ld\n", d > 1.2, (long)(d * 4));
  return 0;
}
