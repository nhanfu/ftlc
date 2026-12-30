int printf(const char *fmt, ...);
int grid[3][4] = { {1,2,3,4}, {5,6,7,8}, {9,10,11,12} };
int main(void) {
  int local[2][3];
  int s = 0;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) local[i][j] = i * 10 + j;
  }
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) s += grid[i][j];
  }
  int *flat = &local[0][0];
  printf("%d %d %d %d\n", s, flat[2], flat[4], flat[5]);
  return (s + flat[3]) & 127;
}
