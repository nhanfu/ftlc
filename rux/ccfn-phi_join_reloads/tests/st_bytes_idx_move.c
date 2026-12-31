int f(unsigned char *p, long k, int c) {
  int r = 0;
  if (p[k] == c) { r = 1; if (c > 3) return r; }
  if (p[k] == c) return r + 1;
  return r + 7;
}
int main(void) { unsigned char a[8]; return f(a, 2, 3); }
