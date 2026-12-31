#include <stdio.h>
int main(void) {
  int (*pf)(const char *, ...) = printf;
  pf("var %d %.1f %s\n", 7, 2.5, "ok");
  return 0;
}
