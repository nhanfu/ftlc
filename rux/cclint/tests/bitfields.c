#include <stdio.h>
struct B { int a : 3; unsigned b : 5; unsigned c : 32; long d : 40; unsigned long e : 20; char f : 2; int : 0; int g : 30; unsigned h : 31; _Bool i : 1; };
struct P { unsigned char x : 4, y : 4; unsigned short z; };
struct Q { char c; int : 5; char d; };
struct R { long long w : 60; char t; };
union U { int a : 3; char c[2]; };
int main(void) {
  struct B s = {1, 2, 3, 4, 5, 1, 7, 8, 1};
  int i = -1; unsigned u = 1; long l = 1;
  printf("%s %s %s %s %s\n", s.a, s.b, s.c, s.d, s.e);
  printf("%s %s %s %s\n", s.f, s.g, s.h, s.i);
  printf("%lu %lu %lu %lu %lu\n", sizeof(struct B), sizeof(struct P), sizeof(struct Q), sizeof(struct R), sizeof(union U));
  printf("%s %s %s %s\n", sizeof(struct B), s.a + 1, s.c + 0, s.b << 1);
  if (s.a < u) return 1;
  if (s.b < i) return 2;
  if (s.c < i) return 3;
  if (i < s.c) return 4;
  if (s.d < u) return 5;
  if (s.e < i) return 6;
  if (s.g < sizeof(int)) return 7;
  if (s.h > i) return 8;
  if (s.b < 0) return 9;
  if (s.c >= 0) return 10;
  if (s.a == 100) return 11;
  if (s.b - 2 < 0) return 12;
  struct P p = {1, 2, 3};
  if (p.x < i) return 13;
  return 0;
}
