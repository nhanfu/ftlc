// static long objects that hold addresses: variables, elements, members, strings and functions
#include <stdio.h>
#include <stdint.h>
static int a, b[4];
int c;
static struct pair { int x, y; } pairs[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
static void f(void) {}
long t[] = { (long)&a, (long)&b[2], (long)&c, (long)b, (long)&c + 4, (long)f, (long)"hi", 7 };
unsigned long u = (unsigned long)&a;
intptr_t more[2][2] = { { (intptr_t)&pairs[1].y, (intptr_t)&a - 8 }, { (intptr_t)(b + 3), 0 } };
struct { long x; int *p; } s = { (long)&c, &a };
union { long l; int *p; } v = { (long)&b[1] };
int main(void) {
  static long loc[] = { (long)&a, (long)&c };
  printf("%d %d %d %d\n", t[0] == (long)&a, t[1] == (long)(b + 2), t[2] == (long)&c, t[3] == (long)b);
  printf("%d %d %d %ld\n", t[4] == (long)&c + 4, t[5] == (long)f, *(char *)t[6] == 'h', t[7]);
  printf("%d %d %d %d\n", u == (unsigned long)&a, s.x == (long)&c, s.p == &a, loc[0] == t[0] && loc[1] == t[2]);
  printf("%d %d %d %d %d\n", *(int *)more[0][0], more[0][1] == (long)&a - 8, more[1][0] == (long)&b[3], (int)more[1][1],
         v.p == &b[1]);
  return 0;
}
