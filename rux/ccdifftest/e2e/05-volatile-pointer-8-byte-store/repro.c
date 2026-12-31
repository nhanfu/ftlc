#include <stdio.h>
int a[4] = {1, 2, 3, 4};
int main(void) {
  volatile int *p = &a[1];
  *p = 9;
  printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
  return 0;
}
