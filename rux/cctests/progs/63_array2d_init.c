#include <stdio.h>
static const int tbl[][3] = {{1, 2, 3}, {4, 5}, {[2] = 9}};
int main(void) {
  int m[2][3] = {{7}, {8, 9}};
  int i, j;
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) printf("%d ", tbl[i][j]);
    printf("\n");
  }
  for (i = 0; i < 2; i++)
    for (j = 0; j < 3; j++) printf("%d ", m[i][j]);
  printf("\n%d\n", (int)(sizeof tbl / sizeof tbl[0]));
  return 0;
}
