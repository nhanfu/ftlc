#include <stdio.h>
int main(void) {
  unsigned int u = 4000000000u;
  int s = (int)u;
  short sh = (short)0xfffe;
  unsigned short us = (unsigned short)-3;
  signed char sc = (signed char)200u;
  unsigned char uc = (unsigned char)-1;
  printf("%d %d %u %d %u\n", s, (int)sh, (unsigned)us, (int)sc, (unsigned)uc);
  printf("%d\n", (int)(u / 3u));
  printf("%d\n", -7 / 2);
  printf("%u\n", (unsigned)-7 / 2u);
  printf("%d %d\n", (-7) % 3, 7 % -3);
  return 0;
}
