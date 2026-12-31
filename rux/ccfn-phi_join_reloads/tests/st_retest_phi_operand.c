int g;
int f(int *p, int e, int c) {
  int r = 0;
  int k = e;
  if (*p == e) { r = *p + c; k = 2; }
  if (*p == k) return r + 1;
  return r + 7;
}
int main(void) { return f(&g, 2, 3); }
