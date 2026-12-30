int printf(const char *fmt, ...);
int grid[2][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 } };
int main(void) {
  int **pp;
  int *p = grid[1];
  pp = &p;
  int r = (*pp)[2] + *((*pp) + 1);
  int (*rowp)[4] = grid;
  int v = rowp[1][3] + (*(rowp + 0))[2];
  int arr[3] = { 4, 5, 6 };
  int *q = arr;
  int **qq = &q;
  *(*qq + 1) += 10;
  printf("%d %d %d %d %d\n", r, v, arr[1], **qq, p[3]);
  return (r + v + arr[1] + p[3]) & 127;
}
