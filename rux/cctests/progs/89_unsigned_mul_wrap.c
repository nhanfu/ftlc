#include <stdio.h>
int main(void) {
  unsigned long a = 0xffffffffUL;
  unsigned int b = 0x10000u;
  int i = 46341;
  long m = (long)i * i;
  printf("%lu\n", a * a);
  printf("%u\n", b * b);
  printf("%ld\n", m);
  printf("%d\n", i * i);
  printf("%u %u\n", 0u - 1u, 3u * 0xaaaaaaabu);
  return 0;
}
