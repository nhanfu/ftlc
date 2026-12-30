int printf(const char *fmt, ...);
char *s1 = "abcdef" + 2;
char *s2 = &"xyz"[1];
struct S { char pad[3]; int *p; char *s; };
int arr[6] = { 1,2,3,4,5,6 };
struct S gs = { { 'a','b','c' }, &arr[4], "hello" + 1 };
int *gp = &arr[3];
int main(void) {
  printf("%s %s %d %s %d\n", s1, s2, *gs.p, gs.s, *gp);
  return (s1[0] + s2[0] + *gs.p + gs.s[0] + *gp) & 127;
}
