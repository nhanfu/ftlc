int printf(const char *fmt, ...);
int a[4] = {1,2,3,4};
char msg[] = "hello";
char *s1 = msg;
char *s2 = "world";
char *s3 = "abcdef" + 2;
int *p1 = a + 2;
int *p2 = &a[3];
struct T { int x; char *s; int *p; };
struct T t = { 9, msg + 1, a + 1 };
int apply(int (*f)(int), int x) { return f(x); }
int plus3(int x) { return x + 3; }
int (*fp)(int) = plus3;
int main(void) {
  printf("%d %d %s %s %s %s %d %d %d\n", *p1, *p2, s1, s2, s3, t.s, t.x, *t.p, apply(fp, 4));
  return 0;
}
