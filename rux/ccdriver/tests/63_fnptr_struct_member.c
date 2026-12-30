int printf(const char *fmt, ...);
struct Ops { int (*bin)(int, int); double (*dop)(double, double); int tag; };
static int add(int a, int b) { return a + b; }
static int mul(int a, int b) { return a * b; }
static double dadd(double a, double b) { return a + b; }
static double dmul(double a, double b) { return a * b; }
struct Ops gops = { mul, dadd, 7 };
int apply(struct Ops *o, int a, int b) { return o->bin(a, b) + (int)o->dop((double)a, (double)b); }
int main(void) {
  struct Ops loc = { add, dmul, 3 };
  struct Ops arr[2] = { { add, dadd, 1 }, { mul, dmul, 2 } };
  int r = apply(&gops, 3, 4) + apply(&loc, 3, 4) + apply(&arr[1], 5, 6);
  int q = gops.bin(10, 20) + loc.bin(7, 8) + arr[0].bin(2, 9);
  double d = gops.dop(2.5, 4.0) + loc.dop(3.0, 2.0);
  printf("%d %d %.1f %d\n", r, q, d, arr[0].tag);
  return (r + q + (int)d + arr[0].tag) & 127;
}
