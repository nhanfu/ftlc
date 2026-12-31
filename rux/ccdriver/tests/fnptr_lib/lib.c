#include <stdarg.h>
#include <string.h>
#include "fnptr.h"
int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }
static double dadd(double a, double b) { return a + b; }
static double dmul(double a, double b) { return a * b; }
static double dsub(double a, double b) { return a - b; }
struct Ops gops[2] = { { add, dadd, "add" }, { mul, dmul, "mul" } };
iop gcur = add;
void set_cur(int k) { gcur = k ? mul : add; }
iop pick_iop(int k) { return k ? gops[1].io : gops[0].io; }
iop make_adder(int k) { static int base = 10; base += k; return add; }
double apply_d(dop f, double a, double b) { return f(a, b); }
double call_d(dop f, double a, double b) { return f(a, b) + 0.5; }
int apply_i(iop f, int a, int b) { return f(a, b); }
long vsum_i(int n, ...) {
  va_list ap; va_start(ap, n);
  long s = 0;
  for (int i = 0; i < n; i++) s += va_arg(ap, int);
  va_end(ap); return s;
}
iop ret_local(int k) { iop tab[3] = { add, mul, add }; return tab[k % 3]; }
iop ret_var(int k) { iop f; if (k) f = mul; else f = add; return f; }
iop ret_param(iop f) { iop g = f; return g; }
double (*pick_dop(int k))(double, double) {
  static dop tab[3] = { dadd, dmul, dsub };
  return tab[k % 3];
}
