struct S { int tag; union { int i; long l; }; };
struct A { char c; struct { int x; short y; }; int z; };
int main(void) {
  struct S s = {1, {42}};
  struct A a = {'k', {7, 8}, 9};
  return s.tag + s.i + a.c + a.x + a.y + a.z;
}
