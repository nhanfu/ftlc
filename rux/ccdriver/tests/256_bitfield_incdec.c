// prefix and postfix ++/--, and the value of an assignment, on bit-fields
int printf(const char *, ...);
struct B { unsigned a : 11; int b : 5; unsigned long c : 42; long d : 20; unsigned e; _Bool f : 1; unsigned char g : 3; };
static int whole(void) {
  struct B v = {0, 15, 0, 524287, 0, 1, 7};
  long r1 = --v.a; long r2 = ++v.b; long r3 = --v.c; long r4 = ++v.d; long r5 = ++v.g; long r6 = --v.f;
  printf("%ld %ld %ld %ld %ld %ld\n", r1, r2, r3, r4, r5, r6);
  struct B *p = &v; v.a = 2047; long s1 = ++p->a; v.b = -16; long s2 = --p->b; v.c = 0; long s3 = p->c -= 1; v.d = 524287; long s4 = p->d += 1; v.a = 0; long s5 = (p->a += -1);
  printf("%ld %ld %ld %ld %ld\n", s1, s2, s3, s4, s5);
  v.a = 0; long t1 = v.a--; long t2 = v.a++; v.c = 0; long t3 = v.c--; long t4 = v.c++; long t5 = (v.c = -1); long t6 = (v.b = 40);
  printf("%ld %ld %ld %ld %ld %ld\n", t1, t2, t3, t4, t5, t6);
  return 0;
}
struct S { int x : 8; unsigned y : 16; short z : 8; unsigned long w : 16; };
static int pieces(void) {
  struct S v = {127, 65535, 127, 65535};
  long a = ++v.x, b = ++v.y, c = ++v.z, d = ++v.w;
  long e = --v.x, f = --v.y, g = (v.x = 200), h = (v.y = 70000);
  long i = v.x++, j = v.y--;
  printf("%ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n", a, b, c, d, e, f, g, h, i, j);
  long k = (long)++v.x * 1000 + ++v.y;
  printf("%ld %d %u\n", k, ++v.x + 1, ++v.w + 1u);
  return 0;
}
int main(void) { return whole() + pieces(); }
