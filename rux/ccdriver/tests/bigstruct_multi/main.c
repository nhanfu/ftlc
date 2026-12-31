#include <stdio.h>
#include "big.h"
int main(void) {
  struct Big b = make_big(3);
  struct Big b2 = make_big(5);
  b2 = b;
  struct Mixed m = make_mixed(2.5, 7);
  struct Mixed m2 = make_mixed(4.0, 1);
  struct Small s = make_small(6);
  struct Tiny t; t.a[0] = 9; t.a[1] = 10; t.a[2] = 11;
  long x = consume_big(b, m, 4, 1.5) + consume_big(b2, m2, 8, 2.5);
  double y = consume_mixed(m, s, t, 1, 2, 3, 4, 5, 6);
  y += consume_mixed(m2, make_small(3), (struct Tiny){{4,5,6}}, 2, 3, 4, 5, 6, 7);
  struct Big arr[3];
  for (int i = 0; i < 3; i++) arr[i] = make_big(i + 1);
  x += arr[2].a[4] + (long)arr[1].d[3];
  struct Big (*pm)(int) = make_big;
  struct Mixed (*px)(double, int) = make_mixed;
  struct Big pb = pm(4);
  struct Mixed pmx = px(1.5, 2);
  printf("%ld %.2f %ld %d %.1f %.1f %d %d\n", x, y, pb.a[3], pb.tag, pmx.d2, (double)s.a, t.a[2], arr[1].tag);
  return (int)(((long)(x + y) + pb.a[0] + (long)pmx.i2) & 127);
}
