#include <stdio.h>
int main(void) {
  printf("%d\n", -(_Bool)1);
  printf("%d\n", -(signed char)-128);
  printf("%d\n", -(unsigned char)200);
  printf("%d\n", (int)sizeof(-(short)1));
  return 0;
}
