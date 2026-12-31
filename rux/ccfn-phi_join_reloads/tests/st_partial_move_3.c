int f(int *q, int e, int c, int d) {
  int r = 0;
  if (!c) { if (*q > 3) r = d; r = r + 5; }
  if (*q == e) return r + 1;
  return r + 7;
}
int main(void) { int g = 2; return f(&g, 2, 0, 1); }
