#include <stdio.h>
#include <stdlib.h>
int main(void) {
  char *end;
  double d = strtod("3.5e2xyz", &end);
  printf("%.3f %s\n", d, end);
  printf("%g\n", strtod("-0.0001234", NULL));
  printf("%.10g\n", 1.0 / 3.0);
  printf("%5.1s|%-4c|%.*s|\n", "abc", 'z', 2, "hello");
  printf("%5s|%-5s|\n", "ab", "cd");
  return 0;
}
