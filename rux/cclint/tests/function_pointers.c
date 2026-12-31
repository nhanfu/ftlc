#include <stdio.h>
typedef int (*iop)(int, int);
static int add(int a, int b) { return a + b; }
static iop gcur = add;
static int sq(int x) { return x * x; }
static int ap(int f(int), int v) { return f(f(v)); }
struct ops { int (*io)(int, int); void (*done)(void); };
static struct ops gops[] = { { add, 0 }, { add, 0 } };
int main(void) {
  int (*fp)(int) = sq;
  int (*tab[2])(int) = { sq, sq };
  int s = gops[0].io(3, 4) + tab[1](2) + ap(sq, 2) + gcur(1, 2);
  if (s < sizeof(fp)) printf("%s\n", fp(1));
  printf("%s %s\n", (*fp)(2), tab[0]);
  return s;
}
