#include <stdio.h>
struct A { char c; _Alignas(16) int x; };
int main(void) {
  _Alignas(64) char buf[3];
  printf("%d %d %d\n", (int)sizeof(struct A), (int)_Alignof(struct A), (int)((unsigned long)buf % 64));
  return 0;
}
