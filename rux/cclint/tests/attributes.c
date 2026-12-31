#include <stdio.h>
__attribute__((deprecated)) static int old(void) { return 1; }
__attribute__((deprecated("use new2"))) int old2(void);
int old3(int x) __attribute__((__deprecated__));
__attribute__((warn_unused_result)) static int must(void) { return 1; }
int must2(void) __attribute__((__warn_unused_result__));
__attribute__((deprecated)) static int gone(void) { return old(); }
int main(void) {
  int (*p)(void) = old;
  int x = old2() + old3(1);
  must();
  (void)must();
  x = must();
  x = (must(), 2);
  if (must()) x++;
  for (must2(); x < 3; must2()) x++;
  1 ? must() : 0;
  must2(), x++;
  printf("%d\n", must());
  return p() + x + gone();
}
