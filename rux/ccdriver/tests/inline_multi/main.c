#include <stdio.h>
#include "inl.h"
int main(void) {
  int r = sadd(2, 3) + spow(2, 5) + madd(4, 5) + other(7);
  r += tucount() + tucount() + shared_counter() + shared_counter();
  r += use_static_counter();
  printf("%d %d\n", r, sadd(spow(2, 3), 4));
  return r & 127;
}
