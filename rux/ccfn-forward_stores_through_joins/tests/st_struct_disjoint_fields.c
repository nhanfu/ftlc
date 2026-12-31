struct S { int a; int b; long c; };
int g;
int f(int c, struct S *s) {
  if (c) s->a = 1; else s->a = 2;
  int b = s->b;
  long cc = s->c;
  if (c) s->b = 7; else s->b = 6;
  return b + (int)cc + s->a + g;
}
int main(void) { struct S t = {0, 0, 0}; return f(1, &t); }
