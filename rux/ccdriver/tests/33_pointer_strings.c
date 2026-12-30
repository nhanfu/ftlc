int printf(const char *fmt, ...);
char *names[4] = { "alpha", "bee", "see", "delta" };
char **cur = names;
int slen(const char *s) { int n = 0; while (s[n]) n++; return n; }
int main(void) {
  int total = 0;
  for (int i = 0; i < 4; i++) {
    int n = slen(names[i]);
    total += n;
    printf("%s=%d ", *(cur + i), n);
  }
  char buf[8];
  char *p = buf;
  for (int i = 0; i < 5; i++) p[i] = (char)('A' + i);
  p[5] = 0;
  printf("%s %d\n", buf, total);
  return total + buf[4];
}
