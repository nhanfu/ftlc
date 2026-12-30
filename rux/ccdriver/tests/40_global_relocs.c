int printf(const char *fmt, ...);
int base[5] = { 10, 20, 30, 40, 50 };
int *pa = base + 3;
int *pb = &base[1];
char *words[3] = { "one", "two", "three" };
char **wp = words + 1;
struct Ref { int *p; char *s; int off; } gr = { base + 2, "hello", 7 };
int main(void) {
  *pa += 5;
  *pb += *pa;
  printf("%d %d %d %s %s\n", *pa, *pb, base[4], words[0], *wp);
  printf("%d %s %d\n", gr.p[1], gr.s, gr.off);
  return (*pa + *pb + gr.p[0] + gr.s[1]) & 127;
}
