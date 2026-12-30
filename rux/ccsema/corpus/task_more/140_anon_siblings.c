struct S { int a; union { int b; unsigned c; }; struct { int d; int e; }; };
int f(void) {
  struct S s = { .a = 1, .c = 2, .e = 3 };
  return s.a + s.b + s.d + s.e;
}
int main(void) { return f(); }
