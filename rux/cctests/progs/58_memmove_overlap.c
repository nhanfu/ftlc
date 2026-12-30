#include <stdio.h>
#include <string.h>
int main(void) {
  char a[] = "0123456789";
  int v[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  int i;
  memmove(a + 2, a, 6);
  printf("%s\n", a);
  memmove(a, a + 3, 5);
  printf("%s\n", a);
  memmove(v + 1, v, 5 * sizeof(int));
  for (i = 0; i < 8; i++) printf("%d ", v[i]);
  printf("\n");
  return 0;
}
