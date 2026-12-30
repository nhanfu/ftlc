#include <stdlib.h>
int main(void) {
  int *p = (int *)malloc(sizeof(int) * 4);
  if (!p) return 1;
  p[0] = 7;
  int v = p[0];
  free(p);
  return v;
}
