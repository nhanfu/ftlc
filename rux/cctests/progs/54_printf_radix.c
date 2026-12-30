#include <stdio.h>
int main(void) {
  printf("%x %X %o\n", 255, 3054, 64);
  printf("%#x %#o %#X\n", 255, 8, 4096);
  printf("%08X|%-6x|%6x\n", 0xbeef, 0xab, 0xcd);
  printf("%x\n", -1);
  printf("%o\n", 0);
  printf("%#x\n", 0);
  return 0;
}
