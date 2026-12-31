#include <stdio.h>
#include <math.h>
#include "fnptr.h"
static double local_d(double a, double b) { return a * 2.0 - b; }
static double local_mul(double a, double b) { return a * b; }
static int local_i(int a, int b) { return a - b; }
int add(int, int);
int mul(int, int);
int main(void) {
  int s = gops[0].io(3, 4) + gops[1].io(3, 4);
  double d = gops[0].dou(2.5, 1.5) + apply_d(local_mul, 3.0, 4.0);
  d += call_d(local_d, 5.0, 2.0);
  d += apply_d(gops[1].dou, 1.5, 2.0);
  set_cur(0); s += gcur(5, 6);
  set_cur(1); s += gcur(5, 6);
  s += apply_i(local_i, 9, 4) + apply_i(pick_iop(1), 4, 5);
  s += ret_local(1)(7, 2) + ret_var(0)(8, 1) + ret_param(mul)(8, 2);
  dop f = pick_dop(2);
  d += f(9.0, 4.0) + pick_dop(1)(2.0, 3.0);
  s += ret_local(1)(6, 3) + ret_var(0)(6, 3) + ret_param(add)(6, 3);
  long (*vfp)(int, ...) = vsum_i;
  long vs = vfp(6, 1, 2, 3, 4, 5, 6) + vsum_i(4, 10, 20, 30, 40);
  double (*libc_f)(double) = sqrt;
  d += libc_f(16.0);
  int (*puts_fp)(const char *) = puts;
  int pr = puts_fp("fnptr-lib");
  iop ia = pick_iop(0);
  iop ib = pick_iop(1);
  int eq = (ia == ret_param(add)) + (ib == gops[1].io) + (ia != ib);
  printf("%d %d %.2f eq=%d %d vs=%ld pr=%d\n", s, gops[1].io(7, 3), d, eq, gcur(2, 3), vs, pr);
  return (s + (int)(d * 2.0) + eq + (int)vs + pr) & 127;
}
