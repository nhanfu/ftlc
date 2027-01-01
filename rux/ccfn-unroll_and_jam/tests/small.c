#include <stdio.h>
#include <string.h>

static int a[256], b[256], m[40][64], v[64], out[40];
static long big[4096];

__attribute__((noinline)) static void add_scaled(int *restrict r, const int *s, long n, long w) {
  for (long i = 0; i < n; i++)
    for (long j = 0; j < w; j++)
      r[j] += s[i];
}

__attribute__((noinline)) static void row_sums(long n, long w) {
  for (int i = 0; i < n; i++) {
    int acc = 0;
    for (long j = 0; j < w; j++) acc += m[i][j];
    out[i] = acc;
  }
}

__attribute__((noinline)) static void may_alias(long *p, long *q, long n, long w) {
  for (long i = 0; i < n; i++)
    for (long j = 0; j < w; j++)
      p[j] += q[j];
}

__attribute__((noinline)) static void scale_cols(long n, long w) {
  for (long i = 0; i < n; i++)
    for (long j = 0; j < w; j++)
      a[j] ^= b[i];
}

int main(void) {
  for (int i = 0; i < 256; i++) a[i] = i * 3, b[i] = 7 - i;
  for (int i = 0; i < 40; i++)
    for (int j = 0; j < 64; j++) m[i][j] = i * j % 23;
  for (int i = 0; i < 4096; i++) big[i] = i % 31;
  for (int n = 0; n < 8; n++) add_scaled(a, b, n, 1 + n * 3);
  add_scaled(a, b, 200, 64);
  row_sums(40, 64);
  long t = 0;
  for (int i = 0; i < 40; i++) t = t * 7 + out[i];
  row_sums(7, 13);
  may_alias(big + 1, big, 9, 100);
  may_alias(big, big + 5, 8, 33);
  may_alias(big + 100, big + 2000, 11, 40);
  may_alias(big + 300, big + 300, 3, 17);
  scale_cols(31, 200);
  scale_cols(2, 5);
  for (int i = 0; i < 256; i++) t = t * 31 + a[i];
  for (int i = 0; i < 4096; i++) t = t * 13 + big[i];
  for (int i = 0; i < 40; i++) t = t * 5 + out[i];
  printf("%ld\n", t);
  return 0;
}
