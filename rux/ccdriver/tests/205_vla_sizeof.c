#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int f(int n) {
  int a[n];
  double d[n + 1];
  char *p[n];
  int m[n][3];
  for (int i = 0; i < n; i++) { a[i] = i; m[i][2] = i * 2; p[i] = 0; }
  printf("%zu %zu %zu %zu %zu %zu %zu\n", sizeof a, sizeof(d), sizeof p, sizeof m, sizeof a / sizeof a[0], sizeof m / sizeof *m, sizeof d[0]);
  memset(a, 0, sizeof a);
  return a[n-1] + m[n-1][2];
}
int main(void) {
  volatile int k = 5;
  printf("%d\n", f(k));
  for (int n = 1; n < 4; n++) { int k2 = n; char buf[k2 * 2]; printf("%zu ", sizeof buf); }
  puts("");
  int c = sizeof(struct { int x; char y; });
  int e = sizeof(union { int x; char y[9]; });
  int g = (int)sizeof(struct Tagged { long a; char b; });
  struct Tagged t = { 1, 2 };
  int x = ((struct { int q, r; }){ 3, 4 }).r;
  printf("%d %d %d %zu %d %ld %zu\n", c, e, g, sizeof t, x, t.a + t.b, _Alignof(struct { char c; double d; }));
  return 0;
}
