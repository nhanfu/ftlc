static const char *pick(const char *s, int c) { return c ? s : (const char *)0; }
static const int *picki(const int *p, int c) { const int *z = (const int *)0; return c ? p : z; }
static char *pickc(char *s, int c) { return c ? s : (char *)0; }
int main(void) {
  const char *s = "abc";
  int x = 5;
  const int *p = &x;
  char buf[4];
  buf[0] = 'a';
  buf[1] = 0;
  return (pick(s, 1) != 0) + (pick(s, 0) == 0) * 2 + (picki(p, 1) != 0) * 4 + (picki(p, 0) == 0) * 8 + (pickc(buf, 1) != 0) * 16;
}
