struct S { char c; short s; int i; long l; };
union U { int i; float f; long l; };
struct BF { unsigned a:3; unsigned b:5; int c:7; };
struct S gs;
union U gu;
int f(struct S *p, int x) {
  p->c = (char)x;
  p->s = (short)(x * 2);
  p->i = x;
  p->l = (long)x * 3;
  return p->c + p->s + p->i + (int)p->l;
}
int bf(struct BF *p, int x) { p->a = x; p->b = x >> 2; p->c = -x; return p->a + p->b + p->c; }
int main(void) { gu.i = 5; return f(&gs, 12) + bf((struct BF*)&gs, 9) + gu.i; }
