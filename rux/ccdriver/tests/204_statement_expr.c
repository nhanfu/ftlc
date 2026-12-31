#include <stdio.h>
#include <stdlib.h>
#define MAX(a,b) ({ __typeof__(a) a_ = (a); __typeof__(b) b_ = (b); a_ > b_ ? a_ : b_; })
#define MIN(a,b) ({ __typeof__(a) a_ = (a); __typeof__(b) b_ = (b); a_ < b_ ? a_ : b_; })
#define CHECK(x) ({ int r_ = (x); if (r_ < 0) { puts("bad"); exit(1); } r_; })
struct P { int x, y; };
static int cnt;
static int next(void) { return ++cnt; }
static int f(int n) { return 100 + ({ int s = 0; for (int i = 0; i < n; i++) { if (i == 3) continue; if (i == 8) break; s += i; } s; }); }
static int g(int n) { return ({ if (n > 0) return n * 7; 5; }) + 1; }
int main(void) {
  int a = MAX(next(), next()), b = MIN(10, next());
  int c = a + ({ int y = next(); y * 3; }) + MAX(a, b) * 2;
  double d = MAX(1.5, 2.25);
  long long e = 1000LL + MAX(MIN(3, 4), MAX(9, 1));
  struct P p = { 4, 5 };
  struct P q = ({ struct P t = p; t.x += 1; t; });
  int m = ({ struct P t = q; t; }).x;
  const char *s = ({ const char *z = "zz"; z; });
  if (({ int k = next(); k > 2; }) && CHECK(a) > 0) printf("yes ");
  while (({ b--; b > 0; })) ;
  ({ printf("void "); });
  int arr[4] = {1,2,3,4};
  int *ap = ({ arr + 1; });
  int sw = ({ int v; switch (cnt) { case 1: v = 1; break; case 4: v = 40; break; default: v = -1; } v; });
  printf("%d %d %d %g %lld %d %d %d %s %d %d %d %d %d %d\n", a, b, c, d, e, p.x, q.x, m, s, ap[1], sw, cnt, f(20), g(0), g(3));
  for (int i = 0; i < 2000; i++) c += MIN(i, ({ int w = i % 7; w; }));
  printf("%d\n", c);
  return 0;
}
