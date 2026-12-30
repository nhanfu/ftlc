static int add(int a, int b) { return a + b; }
static int mul(int a, int b) { return a * b; }
typedef int (*binfn)(int, int);
static binfn gtab[2] = { add, mul };
static int (*gp)(int, int) = add;
static int apply(binfn f, int a, int b) { return f(a, b); }
int main(void) {
  binfn loc[2] = { add, mul };
  int (*q)(int, int) = add;
  int (*r)(int, int) = mul;
  int t = gp(1, 2) + q(3, 4) + r(5, 6);
  t += gtab[0](7, 8) + gtab[1](2, 3);
  t += loc[0](4, 5) + loc[1](6, 7);
  t += apply(add, 8, 9) + apply(mul, 2, 6);
  return t & 255;
}
