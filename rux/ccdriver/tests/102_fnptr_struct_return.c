#include <stdio.h>
typedef struct Pair { int a; int b; } Pair;
typedef struct Big { long a; long b; double c; } Big;
typedef Pair (*pmaker)(int, int);
typedef Big (*bmaker)(long, long);
static Pair mkpair(int a, int b) { Pair p = {a, b}; return p; }
static Big mkbig(long a, long b) { Big x = {a, b, (double)a + (double)b}; return x; }
static pmaker ptab[1] = { mkpair };
static bmaker btab[1] = { mkbig };
int main(void) {
  Pair p = ptab[0](13, -5);
  Big b = btab[0](11, 22);
  printf("%d %d %ld %ld %.1f\n", p.a, p.b, b.a, b.b, b.c);
  return (p.a + p.b + b.a + b.b + (int)b.c) & 127;
}
