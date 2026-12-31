int f(int *p, int e, int c) {
  int r = 0;
  if (*p == e) r = *p + c;
  r = r * 3 + 1;
  if (*p == e) return r + 1;
  return r + 7;
}
int g;
int main(void) { return f(&g, 2, 3) & 1; }
