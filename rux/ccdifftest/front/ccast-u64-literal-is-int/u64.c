#include <stdio.h>
int main(void) {
  unsigned long m = 5;
  printf("%lu\n", 18446744073709551615 / 3);
  printf("%lu\n", 0xffffffffffffffff >> 60);
  printf("%d %d\n", 0xffffffffffffffff > 0, m < 18446744073709551615);
  printf("%d\n", (int)sizeof(0xffffffffffffffffu));
  double d = 0xffffffffffffffff; printf("%g\n", d);
  return 0;
}
