#include <stdio.h>
static int f(double x) {
  _Bool c = x;
  return c + 6;
}
int main(void) {
  printf("%d\n", f(0.5));
  return 0;
}
