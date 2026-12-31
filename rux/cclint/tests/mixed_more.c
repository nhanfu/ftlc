#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum a { A0, A1 };
enum b { B0, B1 };
static int unused_f(void) { return 1; }
static void unused_g(void) { unused_g(); }
int *ip; char *cp; const char *ccp;
void take_cp(char *p);
void f(enum a x, enum b y, int n, double d, const int *ci, void *v, unsigned u) {
  double q = n / 3 * 2.0;
  float r = 1 / 2;
  d = n / 2;
  if (x == y) n++;
  if (x < B1) n++;
  int *p = ci;
  p = ci;
  take_cp(ccp);
  char *s = "lit";
  s = ccp;
  n++;
  n++;
  n++;
  int *m = malloc(sizeof(int));
  char *t = strchr(ccp, 'a');
  printf("%f %f %f %p %p %p %p", q, r, d, p, s, m, t);
  switch (x) { case A0: break; case A1: break; case 5: break; }
  if (n = 1) n++;
  abs(n);
  strlen(s);
  u - 1;
  x == y;
  n == 1;
  !n;
  p;
  if (d == 0.1) n++;
  int sh = 1 << 40;
  n = n / 0;
  if (n & 1 == 0) n++;
  n = x + 1 << 2;
  if (!n == 1) n++;
  if (n < u < d) n++;
  if (n < 0 || n > 0 && n < 5) n++;
  char c = 200;
  short h = 100000;
  unsigned char uc = -1;
  printf("%d%d%d%d", sh, c, h, uc);
}
int main(int argc, char **argv) { f(A0, B0, argc, 1.0, 0, argv, 2u); return 0; }
