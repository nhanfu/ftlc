#include <stdio.h>
#include <string.h>
struct S1 { float a,b; int c; };
struct S2 { float a; int b; };
struct S3 { double a; int b; };
struct S4 { int a; float b; double c; };
struct S5 { float a,b,c; };
struct S6 { float a,b,c,d; };
struct S7 { char a; short b; int c; long d; };
struct S8 { char a[3]; };
struct S9 { char a[17]; };
struct S10 { double d; long l; };
union U1 { double d; long l; };
static struct S1 r1(int k) { struct S1 s = { k+0.5f, k+1.5f, k*3 }; return s; }
static struct S2 r2(int k) { struct S2 s; s.a = k*0.25f; s.b = k*7; return s; }
static struct S3 r3(int k) { struct S3 s; s.a = k*1.25; s.b = k*9; return s; }
static struct S4 r4(int k) { struct S4 s; s.a = k; s.b = k+0.5f; s.c = k*2.5; return s; }
static struct S5 r5(int k) { struct S5 s; s.a=k; s.b=k+1; s.c=k+2; return s; }
static struct S6 r6(int k) { struct S6 s; s.a=k; s.b=k+1; s.c=k+2; s.d=k+3; return s; }
static struct S7 r7(int k) { struct S7 s; s.a=(char)k; s.b=(short)(k*2); s.c=k*3; s.d=k*4; return s; }
static struct S8 r8(int k) { struct S8 s; s.a[0]=(char)k; s.a[1]=(char)(k+1); s.a[2]=(char)(k+2); return s; }
static struct S9 r9(int k) { struct S9 s; for(int i=0;i<17;i++) s.a[i]=(char)(k+i); return s; }
static struct S10 r10(int k) { struct S10 s; s.d=k*0.75; s.l=k*11; return s; }
static union U1 ru(int k) { union U1 u; u.l = (long)k*13; return u; }
static double take1(struct S1 a, struct S2 b, struct S3 c, struct S4 d, double x) {
  return a.a + a.b + a.c + b.a + b.b + c.a + c.b + d.a + d.b + d.c + x;
}
static double take2(struct S5 a, struct S6 b, struct S7 c, struct S8 d, struct S9 e, struct S10 f, union U1 g) {
  double s = a.a+a.b+a.c+b.a+b.b+b.c+b.d+c.a+c.b+c.c+c.d+d.a[0]+d.a[2]+f.d+f.l+(double)g.l;
  for (int i=0;i<17;i++) s += e.a[i];
  return s;
}
static long take3(struct S2 a, struct S3 b, struct S4 c, struct S1 d, struct S8 e,
                  int i1,int i2,int i3,int i4,int i5,int i6,int i7,int i8, double z) {
  return (long)(a.a+a.b+b.a+b.b+c.a+c.b+c.c+d.a+d.b+d.c+e.a[1]+i1+i2+i3+i4+i5+i6+i7+i8+z);
}
static long mutate(struct S1 a, struct S7 b) { a.c = 0; b.d = 0; return a.c + b.d + a.a + b.a; }
int main(void) {
  struct S1 s1 = r1(2); struct S2 s2 = r2(3); struct S3 s3 = r3(4);
  struct S4 s4 = r4(5); struct S5 s5 = r5(6); struct S6 s6 = r6(7);
  struct S7 s7 = r7(8); struct S8 s8 = r8(9); struct S9 s9 = r9(10);
  struct S10 s10 = r10(11); union U1 u = ru(12);
  printf("r1 %.1f %.1f %d\n", s1.a, s1.b, s1.c);
  printf("r2 %.2f %d r3 %.2f %d\n", s2.a, s2.b, s3.a, s3.b);
  printf("r4 %d %.1f %.1f r5 %.0f %.0f %.0f\n", s4.a, s4.b, s4.c, s5.a, s5.b, s5.c);
  printf("r6 %.0f %.0f %.0f %.0f\n", s6.a, s6.b, s6.c, s6.d);
  printf("r7 %d %d %d %ld r8 %d %d %d r9 %d %d\n", s7.a, s7.b, s7.c, s7.d, s8.a[0], s8.a[1], s8.a[2], s9.a[0], s9.a[16]);
  printf("r10 %.2f %ld u=%ld\n", s10.d, s10.l, u.l);
  double t1 = take1(s1,s2,s3,s4,1.5);
  double t2 = take2(s5,s6,s7,s8,s9,s10,u);
  long t3 = take3(s2,s3,s4,s1,s8,1,2,3,4,5,6,7,8,0.5);
  long mt = mutate(s1,s7);
  printf("t %.2f %.2f %ld %ld %d %ld\n", t1, t2, t3, mt, s1.c, s7.d);
  struct S1 (*fp1)(int) = r1;
  struct S4 (*fp4)(int) = r4;
  struct S9 (*fp9)(int) = r9;
  struct S1 q1 = fp1(3); struct S4 q4 = fp4(4); struct S9 q9 = fp9(5);
  printf("fp %.1f %d %.1f %d %d %d %.1f %.1f\n", q1.a, q1.c, q4.c, q9.a[16], q9.a[1], q9.a[2], (double)s4.b, (double)s5.b);
  return (int)((long)(t1 + t2) + t3 + mt + q1.c + s1.c) & 127;
}
