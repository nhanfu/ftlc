#include <stdio.h>
#include <stdbool.h>
int main(void) {
  _Bool a = 5, b = 0;
  bool c = 0.5, d = -0.0;
  int x = 3;
  printf("%d %d %d %d\n", a, b, c, d);
  a = x > 2 && b == 0;
  printf("%d %d\n", a, (_Bool)(x & 4));
  printf("%d\n", (int)(a + c + !d));
  return 0;
}
