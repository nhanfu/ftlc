struct S { long a; long b; };
__attribute__((noinline)) long f(int c, long u, long v) {
  struct S s; struct S t;
  s.a = u; s.b = v; t.a = v; t.b = u;
  struct S *p = c ? &s : &t;
  long r = p->a;
  if (c) r += p->b;
  return r;
}
int main(int argc, char **argv) { return (int)f(argc, argc, argc + 1) + (argv != 0); }
