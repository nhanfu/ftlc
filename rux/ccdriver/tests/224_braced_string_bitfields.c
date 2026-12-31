#include <stdio.h>
struct S { unsigned a : 3, : 0, b : 9; };
struct U { unsigned a : 3, : 5, b : 9; int c; };
static struct S s = {5, 300};
static struct U u = {5, 300, -2};
static char g[] = {"global"};
static char h[8] = {"hi"};
static struct { char t[4]; int n; } r = {{"abc"}, 7}, rs[2] = {{"de", 1}, {{"f"}, 2}};
int main(void) {
  struct S ls = {5, 300}; struct U lu = {5, 300, -2};
  char v[3] = {"ab"}; char w[] = {"local"}; struct { char t[4]; int n; } lr = {{"xy"}, 3};
  printf("%d %d  %d %d %d\n", s.a, s.b, u.a, u.b, u.c);
  printf("%d %d  %d %d %d\n", ls.a, ls.b, lu.a, lu.b, lu.c);
  printf("%s %s %zu %s %zu %s %d %s %d %s %d %s %d\n", v, w, sizeof w, g, sizeof g, h, (int)sizeof h, r.t, r.n, rs[0].t, rs[0].n, rs[1].t, rs[1].n);
  printf("%s %d\n", lr.t, lr.n);
  return 0;
}
