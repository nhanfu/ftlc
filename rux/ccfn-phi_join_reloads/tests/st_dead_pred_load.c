int f(int *p, int e, int c) {
  int r = 0;
  if (c) { return 4; r = *p; }
  if (*p == e) r = *p + c;
  if (*p == e) return r + 1;
  return r + 7;
}
int main(void) { int g = 2; return f(&g, 2, 3); }
