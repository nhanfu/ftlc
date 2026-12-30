#include <stdio.h>
int main(void) {
  int a = -17;
  long b = -1000001L;
  unsigned int c = 0x80000000u;
  printf("%d %d %d\n", a >> 1, a >> 3, a << 2);
  printf("%ld %ld\n", b >> 4, b / 16);
  printf("%u %u\n", c >> 31, c >> 1);
  printf("%d\n", (-1) >> 31);
  return 0;
}
