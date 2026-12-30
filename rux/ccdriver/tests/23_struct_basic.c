int printf(const char *fmt, ...);
struct Point { int x; int y; };
struct Box { struct Point lo; struct Point hi; long tag; };
void make_point(struct Point *out, int x, int y) { out->x = x; out->y = y; }
int main(void) {
  struct Point p;
  struct Box b;
  struct Point *pp = &p;
  pp->x = 3;
  pp->y = -4;
  b.lo = p;
  make_point(&b.hi, 10, 20);
  b.tag = 123456789L;
  printf("p=%d,%d hi=%d,%d tag=%ld\n", pp->x, pp->y, b.hi.x, b.hi.y, b.tag);
  return (p.x + p.y + b.lo.x + b.hi.y) & 127;
}
