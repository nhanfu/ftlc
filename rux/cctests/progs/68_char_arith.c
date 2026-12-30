#include <stdio.h>
int main(void) {
  char c = 'A';
  char d = (char)200;
  unsigned char e = 250;
  int i;
  printf("%d %d\n", c + 1, d);
  printf("%c%c\n", c + 25, 'a' + 2);
  printf("%d\n", e + 10);
  e += 10;
  printf("%u\n", (unsigned)e);
  for (i = 'a'; i < 'f'; i += 2) putchar(i);
  putchar('\n');
  printf("%d\n", '\x41' + '\101');
  return 0;
}
