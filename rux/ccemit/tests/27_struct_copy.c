struct S { int a; long b; char c[11]; };
struct S mk(int x) { struct S s; s.a = x; s.b = x * 2; s.c[0] = 'a'; return s; }
int use(struct S *p) { return p->a + (int)p->b; }
int main(void) {
  struct S x; struct S y;
  x.a = 3; x.b = 4; x.c[0] = 5;
  y = x;
  y = mk(7);
  return use(&y) + y.c[0];
}
