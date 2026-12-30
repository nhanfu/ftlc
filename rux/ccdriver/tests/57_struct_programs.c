int printf(const char *fmt, ...);
struct Big { int a[4]; long b; double c; float d; };
struct Big make_many(int a, int b, int c, int d, int e, int f, int g, int h) {
  struct Big r;
  r.a[0] = a; r.a[1] = b + c; r.a[2] = d + e; r.a[3] = f + g + h;
  r.b = (long)a * b + c * d + e * f + g * h;
  r.c = (double)(a + b + c + d) * 0.5;
  r.d = (float)(e + f + g + h) * 0.25f;
  return r;
}
long consume_many(struct Big x, int a, int b, int c, int d, int e, int f, int g, int h) {
  long s = x.b + (long)(x.c * 4.0) + (long)(x.d * 8.0);
  for (int i = 0; i < 4; i++) s += (long)x.a[i] * (a + b + c + d + e + f + g + h + i);
  return s;
}
struct Big (*pm)(int,int,int,int,int,int,int,int) = make_many;
long (*pc)(struct Big,int,int,int,int,int,int,int,int) = consume_many;
int main(void) {
  struct Big x = make_many(1,2,3,4,5,6,7,8);
  struct Big y = pm(8,7,6,5,4,3,2,1);
  long a = consume_many(x, 1,1,1,1,1,1,1,1);
  long b = pc(y, 2,2,2,2,2,2,2,2);
  printf("%d %d %ld %ld %.1f %.1f\n", x.a[3], y.a[0], a, b, x.c, (double)x.d);
  return (int)(a + b) & 127;
}
