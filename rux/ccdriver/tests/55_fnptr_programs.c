int printf(const char *fmt, ...);
static int tricall(int a, int b, int c) { return a + b + c; }
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static int mul(int a, int b) { return a * b; }
static double dfun(double a, double b) { return a * 2.0 + b; }
static float ffun(float a, float b, int c) { return a + b + (float)c; }
int (*gtab[4])(int, int) = { add, sub, mul, add };
double (*gdf)(double, double) = dfun;
float (*gff)(float, float, int) = ffun;
int (*gtri)(int, int, int) = tricall;
int apply(int (*f)(int, int), int a, int b) { return f(a, b); }
int main(void) {
  int s = 0;
  for (int i = 0; i < 4; i++) {
    int v = gtab[i](9, 4) + apply(gtab[(i + 1) & 3], 8, 3);
    s += v;
    printf("%d ", v);
  }
  double d = gdf(2.5, 1.25);
  float f = gff(1.5f, 2.25f, 3);
  int r = gtri(10, 20, 30);
  printf("| %.2f %.2f %d %d\n", d, (double)f, s, r);
  return (s + (int)d + (int)f + r) & 127;
}
