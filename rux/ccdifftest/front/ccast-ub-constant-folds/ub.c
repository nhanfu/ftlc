#include <stdio.h>
int main(void) {
  printf("%d %d %d\n", 1 << 33, 1 << -1, (int)(1ul >> 64));
  printf("%d %d\n", (int)1e10, (short)-1e10);
  printf("%d\n", (char)(double)200);
  return 0;
}
