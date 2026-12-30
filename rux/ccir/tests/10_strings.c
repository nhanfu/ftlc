char *p = "hello";
const char *q = "a\nb\0c";
int len(const char *s) { int n = 0; while (s[n]) n++; return n; }
int same(const char *a, const char *b) {
  int i = 0;
  while (a[i] && a[i] == b[i]) i++;
  return a[i] == b[i];
}
int main(void) { return len(p) + len(q) + same(p, "hello"); }
