#include <stdio.h>
struct s { int a : 3; int b : 5; signed int c : 7; unsigned d : 4; };
int main(void) {
  struct s x;
  x.a = -4; x.b = -16; x.c = -64; x.d = 15;
  printf("%d %d %d %u\n", x.a, x.b, x.c, x.d);
  x.a = 3; x.b = 15; x.c = 63; x.d = 1;
  printf("%d %d %d %u\n", x.a, x.b, x.c, x.d);
  x.a++; x.b += 1; x.c -= 1; x.d <<= 1;
  printf("%d %d %d %u\n", x.a, x.b, x.c, x.d);
  return 0;
}
