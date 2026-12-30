int printf(const char *fmt, ...);
int vals[7] = { 4, 8, 15, 16, 23, 42, 7 };
int main(void) {
  int *a = vals;
  int *b = vals + 5;
  int *c = &vals[2];
  long d = b - a;
  long e = c - a;
  int r = *(b - 1) + a[1] + *c;
  a += 2;
  b--;
  int cmp = (a < b) + (a == vals + 2) * 2 + (b >= c) * 4;
  printf("%ld %ld %d %d %d\n", d, e, r, *a, *b);
  printf("%d\n", cmp);
  return (int)((r + d + e + cmp) & 127);
}
