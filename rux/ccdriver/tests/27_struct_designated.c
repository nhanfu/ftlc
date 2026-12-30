int printf(const char *fmt, ...);
struct Pair { int a; int b; };
struct Outer { struct Pair p; int vals[3]; char tag; };
struct Outer g = { .p = { .b = 8, .a = 4 }, .vals = { [2] = 9, [0] = 1 }, .tag = 'Z' };
int main(void) {
  struct Outer l = { .tag = 'y', .vals = { 3, 4, 5 }, .p = { 1, 2 } };
  printf("%d %d %d %d %d %c | %d %d %d %d %d %c\n",
    g.p.a, g.p.b, g.vals[0], g.vals[1], g.vals[2], g.tag,
    l.p.a, l.p.b, l.vals[0], l.vals[1], l.vals[2], l.tag);
  return g.p.b + l.p.a + g.vals[2] + l.vals[1];
}
