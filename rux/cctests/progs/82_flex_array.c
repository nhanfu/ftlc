#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct buf { int n; char data[]; };
int main(void) {
  struct buf *b = malloc(sizeof *b + 16);
  b->n = 5;
  memcpy(b->data, "hello", 6);
  printf("%d %s\n", b->n, b->data);
  free(b);
  return 0;
}
