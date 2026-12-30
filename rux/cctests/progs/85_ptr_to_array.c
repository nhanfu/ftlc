#include <stdio.h>
#include <string.h>
static void rowsum(int (*m)[4], int rows, int *out) {
  int r, c;
  for (r = 0; r < rows; r++) {
    out[r] = 0;
    for (c = 0; c < 4; c++) out[r] += m[r][c];
  }
}
int main(void) {
  int m[3][4];
  int out[3];
  int (*pa)[4] = m;
  int i, j;
  for (i = 0; i < 3; i++) for (j = 0; j < 4; j++) m[i][j] = i + j * j;
  rowsum(pa, 3, out);
  printf("%d %d %d\n", out[0], out[1], out[2]);
  printf("%d\n", (int)sizeof *pa);
  memset(m, 0, sizeof m);
  printf("%d\n", m[2][3]);
  return 0;
}
