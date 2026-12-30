#include <stdio.h>
int main(void) {
  unsigned char a = 255, b = 3;
  unsigned short s = 65535;
  unsigned int u = 0;
  a++; b -= 5; s += 2; u--;
  printf("%u %u %u %u\n", a, b, s, u);
  printf("%u\n", (unsigned char)(a * 37));
  printf("%d\n", (signed char)(b << 1));
  return 0;
}
