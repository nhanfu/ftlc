#include <stdio.h>
struct pt { int x, y; };
static int sum(const int *v, int n) { int s = 0; while (n-- > 0) s += *v++; return s; }
int main(void) {
  struct pt p = (struct pt){3, -4};
  int *q = (int[]){10, 20, 30};
  printf("%d %d\n", p.x, p.y);
  printf("%d\n", sum((int[]){1, 2, 3, 4}, 4));
  printf("%d\n", sum(q, 3));
  return 0;
}
