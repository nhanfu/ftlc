#include <stdio.h>
long g(long x) { return x; }
int main(void) {
  printf("%ld %ld %ld %d\n", g(-(unsigned char)1), g(-(unsigned short)3), g(-(_Bool)1), (int)sizeof(-(char)1));
  return 0;
}
