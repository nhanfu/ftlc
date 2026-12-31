unsigned char ub;
int f(unsigned char *q, int c, int e) {
  int r = 0;
  if (*q == e) { r = 1; if (c) return r; }
  if (*q == e) return r + 1;
  return r + 7;
}
int main(void) { return f(&ub, 0, 2); }
