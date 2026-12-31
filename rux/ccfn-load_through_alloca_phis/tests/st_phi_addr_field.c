struct S { int x; int y; long z; };
int f(int c) {
  struct S s = {1, 2, 3}, t = {4, 5, 6};
  struct S *p;
  if (c) p = &s; else p = &t;
  return p->y + (int)p->z;
}
int main(void) { return f(1); }
