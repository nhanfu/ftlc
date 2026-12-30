struct S { int a; union { int b; struct { int c; int d; }; }; };
struct S g = { .a = 1, .b = 7 };
int f(void) {
  struct S s = { .a = 2, .d = 9 };
  return s.a + s.b + s.c + s.d + g.a + g.b;
}
int main(void) { return f(); }
