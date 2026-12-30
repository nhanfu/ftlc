#include <stdio.h>
#include <stdlib.h>
int main(void) {
  char *end;
  unsigned long a = strtoul("4294967300", &end, 10);
  long long b = strtoll("-9223372036854775807", &end, 10);
  unsigned long c = strtoul("ff zz", &end, 16);
  printf("%lu %lld %lu %s\n", a, b, c, end);
  printf("%ld\n", strtol("0x1F", NULL, 0));
  printf("%ld\n", strtol("  -077", NULL, 0));
  return 0;
}
