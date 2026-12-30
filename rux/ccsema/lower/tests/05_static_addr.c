int printf(const char *fmt, ...);
int g1 = 10, g2 = 20;
int arr[5] = { 1, 2, 3, 4, 5 };
int *p1 = &g1;
int *p2 = &arr[3] + 1;
int **pp = &p1;
struct S { int a; int *b; char *s; };
struct S s = { 7, &g2, "xy" };
int *ptrs[3] = { &g1, &arr[1], &g2 };
char *strs[2] = { "abc", "de" };
static int *sp = &g2;
int *spa = &arr[2];
int *(*spp) = &sp;
int f(void) { static int *q = &g1; static int *r = &arr[4]; return *q + *r; }
int main(void) {
  printf("%d %d %d %d %d %d %d %d %d\n", *p1, *p2, **pp, *s.b, s.a, s.s[1], *ptrs[2], *spa, *spp == sp);
  printf("%s %s %c %d\n", strs[0], strs[1], strs[1][1], f());
  return 0;
}
