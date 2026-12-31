#include <stdio.h>
#include <string.h>

struct S1 { char a; short b; int c; };
struct S2 { int a, b; };
struct S3 { long a, b; };
struct S4 { double x, y; };
struct S5 { float a, b, c, d; };
struct S6 { int a; double b; };
struct S7 { char data[17]; };
struct S8 { long a[4]; };
struct S9 { float f[3]; int i; };
union U1 { double d; long l; unsigned char b[8]; };

static struct S1 mk1(int v) { struct S1 s = {(char)v, (short)(v * 3), v * 7}; return s; }
static struct S2 mk2(int a, int b) { struct S2 s = {a, b}; return s; }
static struct S3 mk3(long a, long b) { struct S3 s = {a, b}; return s; }
static struct S4 mk4(double x, double y) { struct S4 s = {x, y}; return s; }
static struct S5 mk5(float a, float b, float c, float d) { struct S5 s = {a, b, c, d}; return s; }
static struct S6 mk6(int a, double b) { struct S6 s = {a, b}; return s; }
static struct S7 mk7(int seed) {
  struct S7 s;
  for (int i = 0; i < 17; i++) s.data[i] = (char)('A' + (seed + i) % 26);
  return s;
}
static struct S8 mk8(long seed) {
  struct S8 s;
  for (int i = 0; i < 4; i++) s.a[i] = seed * (i + 1) + 17;
  return s;
}
static struct S9 mk9(float seed) {
  struct S9 s = {{seed, seed + 1.5f, seed * 2.0f}, (int)(seed * 3.0f)};
  return s;
}

static long use1(struct S1 a, int k) { return a.a + a.b * 2L + a.c * 3L + k; }
static long use2(struct S2 a, struct S2 b) { return (long)a.a * b.b - (long)a.b * b.a; }
static long use3(struct S3 a, long k) { return a.a ^ (a.b + k); }
static double use4(struct S4 a, struct S4 b) { return a.x * b.y - a.y * b.x; }
static double use5(struct S5 a, double k) { return a.a + a.b * 2 + a.c * 3 + a.d * 4 + k; }
static double use6(struct S6 a, struct S6 b, double k) { return a.a * k + a.b + b.a * 2 + b.b * 3; }
static int use7(struct S7 a, struct S7 b, int k) {
  int n = 0;
  for (int i = 0; i < 17; i++) n += (a.data[i] != b.data[i]) + (k > i ? 1 : 0);
  return n;
}
static long use8(struct S8 a, struct S8 b, long k) {
  long s = k;
  for (int i = 0; i < 4; i++) s += a.a[i] * 3 - b.a[i];
  return s;
}
static double use9(struct S9 a, struct S9 b, int k) {
  return a.f[0] + a.f[1] * 2 + a.f[2] * 3 + a.i + b.f[0] - b.f[1] + b.i * k;
}

static long mixmany(int a0, int a1, int a2, int a3, int a4, int a5,
                    struct S2 s, double d0, double d1, double d2,
                    struct S4 t, float f0, long z) {
  return a0 + a1 * 2 + a2 * 3 + a3 * 4 + a4 * 5 + a5 * 6 + s.a * 7 + s.b * 8 +
         (long)(d0 + d1 + d2) + (long)(t.x + t.y) + (long)f0 + z;
}

int main(void) {
  struct S1 s1 = mk1(9);
  printf("S1 %d %d %d %ld\n", s1.a, s1.b, s1.c, use1(s1, 11));
  struct S2 s2 = mk2(5, 8), s2b = mk2(-3, 7);
  printf("S2 %ld\n", use2(s2, s2b));
  struct S3 s3 = mk3(0x123456789LL, -9876543210LL);
  printf("S3 %ld\n", use3(s3, 33));
  struct S4 s4 = mk4(2.5, -4.0), s4b = mk4(1.25, 3.5);
  printf("S4 %.3f\n", use4(s4, s4b));
  struct S5 s5 = mk5(1.25f, -2.5f, 3.75f, 0.5f);
  printf("S5 %.3f\n", use5(s5, 9.125));
  struct S6 s6 = mk6(7, 1.5), s6b = mk6(-2, 4.25);
  printf("S6 %.3f\n", use6(s6, s6b, 2.5));
  struct S7 s7 = mk7(1), s7b = mk7(5);
  printf("S7 %d %.17s\n", use7(s7, s7b, 12), s7.data);
  struct S8 s8 = mk8(13), s8b = mk8(-4);
  printf("S8 %ld\n", use8(s8, s8b, 100));
  struct S9 s9 = mk9(2.25f), s9b = mk9(-1.5f);
  printf("S9 %.3f\n", use9(s9, s9b, 5));
  printf("mix %ld\n", mixmany(1, 2, 3, 4, 5, 6, s2, 0.5, 1.25, 2.75,
                             s4, 3.5f, 17));
  union U1 u;
  u.d = -123.75;
  printf("U %ld %u\n", u.l, (unsigned)u.b[7]);
  return 0;
}
