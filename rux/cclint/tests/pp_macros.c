#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 4
#define ZERO 0
#define BIG 300
#define ONE 1
#define TWO ONE + 1
#define SELF(x) x = x
#define EQ(a,b) ((a) == (b))
#define AND(a,b) ((a) && (b))
#define RET return 0
#define FMT "%d\n"
#define STR "abc"
#define CAST(t, v) ((t)(v))
#define IFX(c) if (c)
#define LOOP(i, n) for (int i = 0; i <= (n); i++)
#define LOG(x) printf("%s\n", x)
#define SHIFT 40
#define SZ(a) (sizeof(a) / sizeof((a)[0]))
#define DECL int tmp
#define DOUB(x) ((x) * 2)
#define MAXV(a, b) ((a) > (b) ? (a) : (b))
typedef unsigned uint;
enum e { E0, E1, E2 };
#define PICK E0
#define CASE_(k) case k:
void sink(int);
int f1(int x, uint u, unsigned char c, enum e v, int *p) {
  int a[N];
  int tmp = 0;
  x = x;
  SELF(x);
  if (EQ(x, x)) x++;
  if (x == x) x++;
  if (AND(u, u)) x++;
  if (u < ZERO) x++;
  if (u < 0) x++;
  if (c > BIG) x++;
  if (c > 300) x++;
  if (x < u) x++;
  if (x < (uint)ONE) x++;
  a[N] = 0;
  a[4] = 0;
  a[ N - 1 + ONE ] = 0;
  LOOP(i, N) a[i] = 0;
  for (int i = 0; i <= N; i++) a[i] = 0;
  x = 1 << SHIFT;
  x = 1 << 40;
  printf(FMT, u);
  printf(FMT, "s");
  printf("%s\n", N);
  printf("%d %d\n", N);
  printf("%d\n", N, ONE);
  LOG(5);
  LOG(x);
  double d = x / TWO;
  double d2 = x / 2;
  double d3 = DOUB(x) / 3;
  float g = ONE / TWO;
  const char *cs = STR;
  char *s = cs;
  IFX(x = 1) x++;
  if (x = N) x++;
  if (x) a[0] = 1; else a[0] = 1;
  if (x) a[0] = ONE; else a[0] = ONE;
  if (x == N) x++; else if (x == N) x--;
  if (x == 2) x++; else if (x == 2) x--;
  int y = MAXV(x, x);
  switch (v) { case PICK: break; CASE_(E1) break; }
  switch (v) { case E0: x++; case E1: x++; break; case E2: break; }
  switch (v) { CASE_(E0) x++; CASE_(E1) x++; break; case E2: break; }
  sink(y + tmp + (int)d + (int)d2 + (int)d3 + (int)g + s[0]);
  RET;
  x++;
  return 1;
}
int f2(int x) {
  int *q = NULL;
  int z;
  sink(z);
  if (q) return 0;
  if (x) RET;
}
int f3(int x) {
  while (x) { break; RET; }
  do { x++; continue; x++; } while (x < N);
  return x && x;
}
