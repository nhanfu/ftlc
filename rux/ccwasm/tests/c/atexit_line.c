#include <stdio.h>
#include <stdlib.h>
static void bye(void) { printf("bye\n"); }
int main(void) {
  atexit(bye);
  int r = puts("hello");
  printf("line=%d puts=%d\n", __LINE__, r);
  return 7;
}
