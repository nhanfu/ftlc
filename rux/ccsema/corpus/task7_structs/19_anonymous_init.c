struct S { int tag; union { int i; long l; }; };
int main(void) {
  struct S s = {1, {42}};
  return s.tag + s.i;
}
