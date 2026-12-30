int m[4][5];
int f(int i, int j) { m[i][j] = i * 5 + j; return m[j][i]; }
int main(void) {
  int s = 0;
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 5; j++) s += f(i, j);
  return s;
}
