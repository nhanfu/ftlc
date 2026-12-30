int printf(const char *fmt, ...);
struct S { int a; long b; double c; };
struct S gs = { 10, 20, 1.5 };
int *gp = &gs.a;
long *gq = &gs.b;
double *gr = &gs.c;
int main(void) {
  *gp += 5;
  *gq *= 2;
  *gr += 0.25;
  printf("%d %ld %.2f\n", gs.a, gs.b, gs.c);
  return gs.a + (int)gs.b + (int)(gs.c * 4.0);
}
