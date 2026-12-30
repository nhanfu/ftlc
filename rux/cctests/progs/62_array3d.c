#include <stdio.h>
int cube[3][4][5];
int main(void) {
  int i, j, k, total = 0;
  for (i = 0; i < 3; i++)
    for (j = 0; j < 4; j++)
      for (k = 0; k < 5; k++)
        cube[i][j][k] = i * 100 + j * 10 + k;
  for (i = 0; i < 3; i++) total += cube[i][i][i + 1];
  printf("%d %d %d\n", total, cube[2][3][4], (int)sizeof cube);
  printf("%d\n", *(&cube[1][2][0] + 3));
  return 0;
}
