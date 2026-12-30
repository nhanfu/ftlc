struct S { int tag; union { int i; long l; }; };
struct A { char c; struct { int x; short y; }; int z; };
int main(void) {
  struct S s; s.tag = 1; s.i = 42;
  struct A a; a.x = 3; a.y = 4;
  return s.tag + s.i + a.x + a.y;
}
