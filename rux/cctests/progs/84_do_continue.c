#include <stdio.h>
int main(void) {
  int i = 0, s = 0;
  do {
    i++;
    if (i % 3 == 0) continue;
    s += i;
  } while (i < 20);
  printf("%d\n", s);
  for (int a = 0, b = 10; a < b; a += 2, b--) {
    if (a == 4) continue;
    if (b == 7) break;
    printf("%d,%d ", a, b);
  }
  printf("\n");
  return 0;
}
