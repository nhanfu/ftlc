int g;
int f(int *p, int e, int c) {
  int r = 0;
  if (*p == e && c) r = *p + 1;
  if (*p == e) return r + 1;
  return r + 7;
}
int main(void) { return f(&g, 2, 3); }
