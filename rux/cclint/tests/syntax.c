#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
typedef int (*op_t)(int, int);
typedef int fn_t(int);
typedef void (*cb_t)(void *, const char *, ...);
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
struct ops { int (*bin)(int, int); double (*dop)(double); const char *name; int tag; };
struct bits { unsigned a : 3; int b : 5; unsigned : 4; unsigned c : 8; };
struct P { int x, y; };
struct U { int tag; union { int i; long l; }; struct { int q; }; };
int (*gtab[3])(int, int) = { add, sub, add };
struct P gp = { .y = 2, .x = 1 };
int nums[] = { [4] = 40, [1] = 10 };
struct ops go = { .bin = add, .name = "go" };
int apply(int (*f)(int, int), int a, int b) { return f(a, b); }
int use_fp(struct ops *o, int n, const int *cp) {
  int (*fp)(int, int) = add;
  op_t q = &sub;
  int (*unused_fp)(int);
  int unused_bits;
  int r = fp(1, 2) + q(3, 4) + (*fp)(n, n) + gtab[1](2, 3) + o->bin(n, 1) + apply(add, 1, 2) + apply(o->bin, n, n);
  int (*g2)(int *);
  struct bits bb = { 1, 2, 3 };
  bb.a = n;
  r += bb.a + bb.c;
  struct P p = (struct P){ 1, 2 };
  int *ip = (int[]){ 1, 2, 3 };
  r += ((struct P){ .x = 3 }).x + (int){ 7 } + ip[2] + p.x;
  r += nums[5] + nums[4];
  struct U u = { .tag = 1 };
  u.i = 3;
  r += u.q + u.l;
  int grid[2][4];
  int (*rowp)[4] = grid;
  r += rowp[1][2] + INT_MAX + INT8_MIN;
  int arr[sizeof(struct P)];
  arr[8] = 1;
  arr[7] = 0;
  unsigned un = 3;
  if (un < INT8_MAX) r++;
  if (n < un) r++;
  int k = n / 2;
  double d = o->dop(n / 2);
  o->bin = sub;
  if (r = fp(1, 2)) r++;
  return r + k + (int)d + arr[7];
}
static void rec(int n) { rec(n + 1); }
__attribute__((noreturn)) void die(void) { exit(1); }
int main(void) {
  struct ops o = { add, 0, "x", 1 };
  if (use_fp(&o, 1, 0)) die();
  return SEEK_SET;
}
long long widths(void) { return (long long)(UINT64_C(1) << 40) + (INT32_C(1) << 40); }
