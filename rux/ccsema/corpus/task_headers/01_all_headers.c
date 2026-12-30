#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <ctype.h>
#include <math.h>
int main(void) {
  char *p = (char *)malloc(16);
  if (!p) return 1;
  strcpy(p, "abc");
  size_t n = strlen(p);
  puts(p);
  uint32_t x = 0x12345678u;
  bool ok = isalpha('a');
  double y = sin((double)n) + pow(2.0, 3.0);
  int is = isalpha('b');
  free(p);
  return (int)(n - 3) + (int)(x >> 24) + (ok ? 1 : 0) + (int)y + is;
}
