#include <stdio.h>
#include "common.h"

int main(void) {
  struct Pair p = { 3, 4 };
  int x = bump(2);
  int y = other_value(30);
  printf("%d %d %d %s\n", add_pair(&p), x, y, label);
  return (add_pair(&p) + x + y + counter + table[3]) & 127;
}
