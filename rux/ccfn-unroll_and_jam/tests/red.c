#include <stdio.h>

static long m[64][64], tag[64], out[64];
static int w[64];

__attribute__((noinline)) static long red(long n, long c) {
  long acc = 0;
  for (long i = 0; i < n; i++) {
    tag[i] = i + c;
    for (long j = 0; j < c; j++) acc += m[i][j];
  }
  return acc;
}

__attribute__((noinline)) static long red2(long n, long c) {
  long s = 0, t = 1;
  for (long i = 0; i < n; i++) {
    tag[i] ^= 5;
    for (long j = 0; j < c; j++) s += m[i][j], t ^= m[i][j] << 1;
  }
  return s * 31 + t;
}

__attribute__((noinline)) static void rmw32(int *p, int n, int c) {
  for (int i = 0; i < n; i++)
    for (int j = 0; j < c; j++)
      p[j] += i;
}

int main(void) {
  for (int i = 0; i < 64; i++)
    for (int j = 0; j < 64; j++) m[i][j] = i * 7 + j;
  long r = 0;
  for (long n = 0; n < 9; n++) r = r * 3 + red(n, 5 + n) + red2(n, 2 * n);
  r = r * 3 + red(64, 64) + red2(63, 61);
  for (int n = 0; n < 7; n++) rmw32(w, n, 10 + n);
  for (int i = 0; i < 64; i++) r = r * 31 + w[i] + tag[i] + out[i];
  printf("%ld\n", r);
  return 0;
}
