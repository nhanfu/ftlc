#include <stdio.h>
enum color { RED, GREEN = 5, BLUE, MAGENTA = BLUE * 4, WHITE = -2, AFTER };
int main(void) {
  enum color c = BLUE;
  printf("%d %d %d %d %d %d\n", RED, GREEN, BLUE, MAGENTA, WHITE, AFTER);
  c = (enum color)(c + 1);
  printf("%d\n", c);
  return 0;
}
