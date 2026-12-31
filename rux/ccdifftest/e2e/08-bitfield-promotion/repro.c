#include <stdio.h>
struct B { unsigned a : 3; unsigned long b : 31; long c : 5; } s = {1, 1, 1};
int main(void) {
  printf("%d %d %d %d\n", s.a - 2 < 0, s.a > -1, s.b - 2 < 0, (int)sizeof(s.c + 0));
  return 0;
}
