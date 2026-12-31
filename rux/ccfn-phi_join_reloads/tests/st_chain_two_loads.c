int g;
int f(int *q, int c, int e) {
  int r = 0;
  if (*q == e) { r = *q + 1; if (c) return r; }
  if (*q == e) return r + 1;
  return r + 7;
}
int main(void) { return f(&g, 0, 2); }
