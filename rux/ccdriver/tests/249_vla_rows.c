#include <stdio.h>
#include <stdlib.h>
static void fill(int n, int m, int a[n][m]) { for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) a[i][j] = i * 10 + j; }
static int sum(int n, int m, int a[][m]) { int s = 0; for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) s += a[i][j]; return s + (int)sizeof(a[0]) + (int)sizeof a; }
static int rowsum(int m, int *r) { int s = 0; while (m--) s += r[m]; return s; }
static void mm(int n, double A[n][n], double B[n][n], double C[n][n]) { for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { C[i][j] = 0; for (int k = 0; k < n; k++) C[i][j] += A[i][k] * B[k][j]; } }
static int tri(int n, int (*p)[n]) { return p[1][2] + (*p)[1]; }
int main(int argc, char **argv) {
  int n = 2 + argc, m = 4;
  int a[n][m];
  fill(n, m, a);
  printf("%d %d %zu %zu %zu\n", sum(n, m, a), rowsum(m, a[2]), sizeof a, sizeof a[0], sizeof a[0][0]);
  m = 100;
  printf("%d %zu %d\n", a[2][3], sizeof a[1], tri(4, a));
  int (*p)[n] = malloc(n * sizeof *p);
  for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) p[i][j] = i + j;
  printf("%d %d %zu %d\n", p[2][2], (*p)[1], sizeof *p, tri(n, p));
  int c[3][n]; c[2][n-1] = 7; printf("%d %zu\n", c[2][2], sizeof c);
  double (*A)[n] = malloc(sizeof(double) * n * n), (*B)[n] = malloc(n * n * sizeof(double)), (*C)[n] = malloc(n * sizeof *C);
  for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { A[i][j] = i + j; B[i][j] = i - j; }
  mm(n, A, B, C); printf("%g %g\n", C[0][0], C[n-1][n-1]);
  int d[n][n + 1][2]; d[1][2][1] = 5; d[n-1][n][1] = 9; printf("%d %d %zu %zu\n", d[1][2][1], d[2][3][1], sizeof d, sizeof d[0]);
  free(p); free(A); free(B); free(C);
  return 0;
}
