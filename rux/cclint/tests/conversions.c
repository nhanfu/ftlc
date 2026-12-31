#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct s { char *name; const char *cn; };
void g(char *p, int *q);
char *ret(const char *p) { return p; }
double half(int n) { return n / 2; }
void h(double x);
void f(const char *cp, const int ci, int n, struct s *s, const struct s *cs, volatile int *vp) {
  g(cp, &ci);
  char *a[2] = { cp, 0 };
  struct s v = { cp, cp };
  s->name = cp;
  s->name = cs->name;
  s->name = cs->cn;
  int *w = vp;
  char *x = n ? cp : 0;
  char *y = cp + 1;
  char *z = "abc";
  char *m = (char *)cp;
  void *vv = cp;
  strcpy(cp, "a");
  memset(cp, 0, 1);
  free(cp);
  h(n / 2);
  double d = n;
  d += n / 3;
  d = n / (n - 1);
  d = (double)(n / 2);
  d = 7 / 2;
  d = 8 / 2;
  d = 1 + n / 2;
  d = (n / 2);
  float fa[2] = { n / 2, 1 };
  d = n > 0 ? n / 2 : 0;
  printf("%f", n / 2);
}
