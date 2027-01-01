#include <stdio.h>

#define N 64
static double A[N][N], B[N][N], C[N][N], x[N], y[N];
static int M[N][N], v[N], out[N];

__attribute__((noinline)) static void matmul(int n) {
  for (int i = 0; i < n; i++)
    for (int k = 0; k < n; k++)
      for (int j = 0; j < n; j++)
        C[i][j] += A[i][k] * B[k][j];
}

__attribute__((noinline)) static void axpy(double *restrict r, const double *m, const double *s, int n) {
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      r[j] += s[i] * m[i * n + j];
}

__attribute__((noinline)) static void sums(int n) {
  for (int i = 0; i < n; i++) {
    int acc = out[i];
    for (int j = 0; j < n; j++) acc += M[i][j] * v[j];
    out[i] = acc;
  }
}

__attribute__((noinline)) static void alias_add(int *a, int *b, int n, int m) {
  for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
      a[j] += b[i * 8 + j];
}

static int buf[4096];

int main(void) {
  for (int i = 0; i < N; i++) {
    x[i] = i % 7;
    v[i] = i % 5 - 2;
    for (int j = 0; j < N; j++) {
      A[i][j] = (i * j) % 11;
      B[i][j] = (i + j) % 13;
      M[i][j] = (i * 3 + j) % 9;
    }
  }
  for (int n = 0; n <= 9; n++) matmul(n);
  matmul(N);
  axpy(y, &A[0][0], x, N);
  sums(N);
  sums(7);
  for (int i = 0; i < 4096; i++) buf[i] = i % 17;
  alias_add(buf, buf + 64, 12, 20);
  alias_add(buf + 3, buf, 9, 8);
  alias_add(buf + 100, buf + 2000, 5, 33);
  double s = 0;
  long t = 0;
  for (int i = 0; i < N; i++) {
    s += y[i] + C[i][(i * 7) % N] + C[N - 1][i];
    t += out[i];
  }
  for (int i = 0; i < 4096; i++) t = t * 31 + buf[i];
  printf("%.1f %ld\n", s, t);
  return 0;
}
