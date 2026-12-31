#include <stdio.h>
struct S { unsigned a : 3, : 0, b : 9; };
struct U { unsigned a : 3, : 5, b : 9; };
static struct S s = {5, 300};
static struct U u = {5, 300};
int main(void) {
  struct S ls = {5, 300}; struct U lu = {5, 300};
  printf("%d %d  %d %d\n", s.a, s.b, u.a, u.b);
  printf("%d %d  %d %d\n", ls.a, ls.b, lu.a, lu.b);
  return 0;
}
