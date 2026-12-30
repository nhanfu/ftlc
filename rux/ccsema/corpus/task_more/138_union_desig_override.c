struct A { int x; union { int y; struct { int z; int w; }; }; };
int f(void) {
  struct A a = { .y = 5, .w = 8 };
  return a.x + a.y + a.z + a.w;
}
int main(void) { return f(); }
