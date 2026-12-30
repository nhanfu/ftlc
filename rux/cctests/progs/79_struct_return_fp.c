#include <stdio.h>
struct v2 { double x, y; };
struct mixed { int a; float b; char c; };
struct v2 scale(struct v2 p, double k) { struct v2 r; r.x = p.x * k; r.y = p.y * k; return r; }
struct mixed mk(int a, float b, char c) { struct mixed m; m.a = a; m.b = b; m.c = c; return m; }
struct big { long v[5]; };
struct big fill(long s) { struct big b; int i; for (i = 0; i < 5; i++) b.v[i] = s + i; return b; }
int main(void) {
  struct v2 p = {1.25, -2.0};
  struct v2 q = scale(p, 4.0);
  struct mixed m = mk(-7, 0.5f, 'k');
  struct big b = fill(100);
  printf("%.2f %.2f\n", q.x, q.y);
  printf("%d %.2f %c\n", m.a, m.b, m.c);
  printf("%ld %ld\n", b.v[0], b.v[4]);
  return 0;
}
